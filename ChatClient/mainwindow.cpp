#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QtEndian>
#include <QtEndian>
#include <cstring>
#include <QTextCursor>
#include <QTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    socket = new QTcpSocket(this);

    ui->messageLineEdit->setEnabled(false);
    ui->sendButton->setEnabled(false);

    connect(ui->connectButton, &QPushButton::clicked, this, [=]() {
        QString ip = ui->serverIpLineEdit->text();
        QString portText = ui->portLineEdit->text();
        QString nickname = ui->nicknameLineEdit->text();

        if (ip.isEmpty() || portText.isEmpty() || nickname.isEmpty()) {
            ui->chatTextEdit->append("IP, port and nickname cannot be empty");
            return;
        }

        bool ok = false;
        quint16 port = portText.toUShort(&ok);

        if (!ok) {
            ui->chatTextEdit->append("invalid port");
            return;
        }

        ui->chatTextEdit->append("connecting to " + ip + ":" + QString::number(port));

        socket->connectToHost(ip, port);
    });

    connect(socket, &QTcpSocket::connected, this, [=]() {
        ui->chatTextEdit->append("connected to server");

        ui->messageLineEdit->setEnabled(true);
        ui->sendButton->setEnabled(true);

        QString nickname = ui->nicknameLineEdit->text();
        QString loginMsg = "login|" + nickname;

        sendMessageToServer(loginMsg);
    });

    connect(socket, &QTcpSocket::disconnected, this, [=]() {
        ui->chatTextEdit->append("disconnected from server");

        ui->messageLineEdit->setEnabled(false);
        ui->sendButton->setEnabled(false);
    });

    connect(socket, &QTcpSocket::readyRead, this, [=]() {
        receiveBuffer.append(socket->readAll());

        while (true) {
            if (receiveBuffer.size() < 4) {
                return;
            }

            quint32 networkLength = 0;
            memcpy(&networkLength, receiveBuffer.constData(), 4);

            quint32 length = qFromBigEndian(networkLength);

            if (length == 0 || length > 4096) {
                ui->chatTextEdit->append("invalid message from server");
                socket->disconnectFromHost();
                return;
            }

            if (receiveBuffer.size() < 4 + static_cast<int>(length)) {
                return;
            }

            QByteArray body = receiveBuffer.mid(4, length);
            receiveBuffer.remove(0, 4 + length);

            QString text = QString::fromUtf8(body);
            QString time = QTime::currentTime().toString("HH:mm:ss");
            ui->chatTextEdit->append("[" + time + "] " + text);
        }
    });

    connect(socket, &QTcpSocket::errorOccurred, this, [=](QAbstractSocket::SocketError) {
        ui->chatTextEdit->append("socket error: " + socket->errorString());
    });

    connect(ui->sendButton, &QPushButton::clicked, this, [=]() {
        QString message = ui->messageLineEdit->text();

        if (message.isEmpty()) {
            return;
        }

        QString chatMsg = "chat|" + message;

        sendMessageToServer(chatMsg);

        QString time = QTime::currentTime().toString("HH:mm:ss");
        ui->chatTextEdit->append("[" + time + "] Me: " + message);

        ui->messageLineEdit->clear();
    });

    connect(ui->messageLineEdit, &QLineEdit::returnPressed, this, [=]() {
        ui->sendButton->click();
    });

    connect(ui->searchButton, &QPushButton::clicked, this, [=]() {
        QString keyword = ui->searchLineEdit->text();

        if (keyword.isEmpty()) {
            return;
        }

        bool found = ui->chatTextEdit->find(keyword);

        if (!found) {
            ui->chatTextEdit->moveCursor(QTextCursor::Start);
            found = ui->chatTextEdit->find(keyword);
        }

        if (!found) {
            //ui->chatTextEdit->append("search not found: " + keyword);
            ui->statusbar->showMessage("search not found: " + keyword, 3000);
        }
    });

    connect(ui->searchLineEdit, &QLineEdit::returnPressed, this, [=]() {
        ui->searchButton->click();
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::sendMessageToServer(const QString& message)
{
    QByteArray body = message.toUtf8();

    quint32 length = body.size();
    quint32 networkLength = qToBigEndian(length);

    QByteArray packet;
    packet.append(reinterpret_cast<const char*>(&networkLength), sizeof(networkLength));
    packet.append(body);

    socket->write(packet);
}