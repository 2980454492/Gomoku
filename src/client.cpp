#include "client.h"

#include <QJsonDocument>

Client::Client(QWidget* parent)
    : Online(parent)
{
    setupUi();
    connectSignals();
}

bool Client::connectToServer(const QString& ip, int port)
{
    m_socket->connectToHost(ip, port);
    return m_socket->waitForConnected(3000); // 等待3秒连接
}

void Client::onOkButtonClicked()
{
    QString ip = m_serverIPEdit->text().trimmed();
    if (connectToServer(ip))
    {
        emit connected();
    }
    else
    {
        m_connectionErrorLabel->show();
        QTimer::singleShot(2000, this, [this]() {
            m_connectionErrorLabel->hide();
            });
    }
}

void Client::setupUi()
{
    QSize centralSize = QSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    this->setFixedSize(centralSize);
    QFont font = QFont(GOMOKU_CHINESE_FONT, 15);
    font.setBold(true);

    // 设置加入房间的输入确定按钮样式
    m_confirmConnectButton = new QPushButton(this);
    QRectF rectF = QRectF(0.45, 0.6, 0.2, 0.06);
    int x = rectF.left() * SCREEN_WIDTH;
    int y = rectF.top() * SCREEN_HEIGHT;
    int width = rectF.width() * SCREEN_WIDTH;
    int height = rectF.height() * SCREEN_HEIGHT;
    m_confirmConnectButton->setGeometry(x, y, width, height);
    m_confirmConnectButton->setText(QString(u8"确定"));
    m_confirmConnectButton->setFont(font);

    // 设置加入房间的服务器IP地址输入提示标签样式
    m_serverIPLabel = new QLabel(this);
    rectF = QRectF(0.2, 0.45, 0.3, 0.06);
    x = rectF.left() * SCREEN_WIDTH;
    y = rectF.top() * SCREEN_HEIGHT;
    width = rectF.width() * SCREEN_WIDTH;
    height = rectF.height() * SCREEN_HEIGHT;
    m_serverIPLabel->setGeometry(x, y, width, height);
    m_serverIPLabel->setText(QString(u8"请输入服务器IP地址"));
    m_serverIPLabel->setFont(font);
    m_serverIPLabel->setAlignment(Qt::AlignCenter);

    // 设置加入房间服务器IP地址输入框样式
    m_serverIPEdit = new QLineEdit(this);
    rectF = QRectF(0.55, 0.45, 0.2, 0.06);
    x = rectF.left() * SCREEN_WIDTH;
    y = rectF.top() * SCREEN_HEIGHT;
    width = rectF.width() * SCREEN_WIDTH;
    height = rectF.height() * SCREEN_HEIGHT;
    m_serverIPEdit->setGeometry(x, y, width, height);
    m_serverIPEdit->setFont(font);

    // 设置加入房间的服务器IP地址输入提示标签样式
    m_connectionErrorLabel = new QLabel(this);
    rectF = QRectF(0.3, 0.8, 0.4, 0.04);
    x = rectF.left() * SCREEN_WIDTH;
    y = rectF.top() * SCREEN_HEIGHT;
    width = rectF.width() * SCREEN_WIDTH;
    height = rectF.height() * SCREEN_HEIGHT;
    m_connectionErrorLabel->setGeometry(x, y, width, height);
    m_connectionErrorLabel->setText(QString(u8"加入房间失败：服务器IP地址不存在"));
    m_connectionErrorLabel->setFont(font);
    m_connectionErrorLabel->setAlignment(Qt::AlignCenter);
    m_connectionErrorLabel->hide();
}

void Client::connectSignals()
{
    connect(m_socket, &QTcpSocket::readyRead, this, &Client::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &Client::onDisconnect);
    connect(m_confirmConnectButton, &QPushButton::clicked, this, &Client::onOkButtonClicked);
}