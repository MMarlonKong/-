# 跨平台即时聊天系统

## 1. 项目简介

本项目是一个基于 TCP 的跨平台即时聊天系统，实现了 Linux 服务端、命令行客户端和 Qt 图形客户端。

项目主要用于学习和实践网络编程、I/O 多路复用、自定义通信协议、Qt 图形界面开发以及 Git/GitHub 项目管理。

当前版本支持多个客户端同时连接服务器，客户端可以设置昵称并进行群聊通信。

## 2. 技术栈

- C++
- Linux Socket API
- TCP
- select I/O 多路复用
- Qt Widgets
- QTcpSocket
- Git / GitHub

## 3. 已实现功能

### 服务端

- 创建 TCP 监听 socket
- 绑定 IP 和端口
- 监听客户端连接
- 使用 select 模型同时处理多个客户端
- 支持客户端连接和断开
- 维护在线客户端列表
- 支持昵称登录
- 支持群聊消息广播
- 支持客户端退出通知
- 支持非法消息过滤
- 使用自定义协议处理 TCP 粘包 / 半包问题

### 命令行客户端

- 连接服务器
- 输入昵称
- 发送聊天消息
- 接收服务端广播
- 支持 IP 和端口配置
- 使用与服务端一致的通信协议

### Qt 图形客户端

- 图形化输入服务器 IP、端口和昵称
- 连接服务器
- 连接状态显示
- 发送聊天消息
- 接收并显示群聊消息
- 支持回车发送消息
- 使用 QTcpSocket 实现网络通信

## 4. 项目目录结构

```text
ChatProject/
├── ChatServer/              # Linux 服务端
│   ├── main.cpp
│   └── makefile
│
├── ChatClientConsole/       # 命令行客户端
│   ├── main.cpp
│   └── makefile
│
├── ChatClient/              # Qt 图形客户端
│   ├── ChatClient.pro
│   ├── main.cpp
│   ├── mainwindow.h
│   ├── mainwindow.cpp
│   └── mainwindow.ui
│
├── Common/                  # 公共通信协议模块
│   ├── Protocol.h
│   └── Protocol.cpp
│
├── Docs/                    # 项目文档
│   └── protocol.md
│
└── README.md