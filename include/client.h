#pragma once

#include "online.h"

class Client : public Online
{
    Q_OBJECT
public:
    explicit Client(QWidget* parent = nullptr);
    bool connectToServer(const QString& ip, int port = 12345); // 连接服务器

public slots:
    void onOkButtonClicked();  // 点击确定按钮

private:
    void setupUi();
    void connectSignals();

private:
    QLabel* m_serverIPLabel;              // 服务器IP地址的提示标签
    QLineEdit* m_serverIPEdit;            // 服务器IP地址的输入框
    QPushButton* m_confirmConnectButton;  // 加入房间的输入确定按钮
    QLabel* m_connectionErrorLabel;       // 连接服务器失败标签
};