#pragma once

#include "global.h"
#include <QTcpSocket>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonParseError>

#include <qDebug>

class Online : public QWidget
{
    Q_OBJECT
public:
    explicit Online(QWidget* parent = nullptr);

    // 发送消息接口
    void sendMove(int x, int y, Qt::GlobalColor color); // 发送落子消息
    void sendRegret(); // 发送悔棋消息
    void sendDisconnect();   // 发送断开连接消息

signals:
    void connected();       // 连接成功信号
    void recvMove(int x, int y, Qt::GlobalColor color); // 收到落子消息
    void recvRegret();      // 收到悔棋消息
    void recvDisconnect();  // 收到断开连接消息
    void returnButtonClicked();

public slots:
    void onReadyRead();     // 收到客户端数据
    void onDisconnect();    // 断开连接
    void onReturnButtonClicked();

private:
    void sendData(const QJsonObject& obj); // 通用发送函数

protected:
    QTcpSocket* m_socket; // 存储连接的客户端socket
    QPushButton* m_returnButton;
};