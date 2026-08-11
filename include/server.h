#pragma once

#include "online.h"
#include <QTcpServer>
#include <QNetworkInterface>

class Server : public Online
{
    Q_OBJECT
public:
    explicit Server(QWidget* parent = nullptr);
    bool start(int port = 12345); // 启动服务器，监听端口

private slots:
    void onNewConnection(); // 新客户端连接

private:
    void setupUi();
    QStringList getLocalIPs();  //获取本机非回环IPv4地址

private:
    QTcpServer* m_server;
    QLabel* m_serverWaitingLabel;    // 服务器等待连接标签
    QLabel* m_ipLabel;   // 服务器的IP地址标签
};