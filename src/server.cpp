#include "server.h"

Server::Server(QWidget* parent)
    : Online(parent)
{
    setupUi();
}

bool Server::start(int port)
{
    m_server = new QTcpServer(this);
    if (!m_server->listen(QHostAddress::Any, port)) 
    {
        return false;
    }
    connect(m_server, &QTcpServer::newConnection, this, &Server::onNewConnection);

    // 获取IP地址字符串
    QStringList ipList = getLocalIPs();
    QString ip = ipList.join("\n");
    m_ipLabel->setText(QString(u8"服务器IP地址：\n") + ip);
    
    return true;
}

void Server::onNewConnection()
{
    // 建立TCP连接
    m_socket = m_server->nextPendingConnection();

    // 停止服务器监听，不再接收新的连接
    m_server->close();

    connect(m_socket, &QTcpSocket::readyRead, this, &Server::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &Server::onDisconnect);

    emit connected();
}

void Server::setupUi()
{
    QSize centralSize = QSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    this->setFixedSize(centralSize);
    QFont font = QFont(GOMOKU_CHINESE_FONT, 15);
    font.setBold(true);

    // 设置服务器等待连接标签样式
    m_serverWaitingLabel = new QLabel(this);
    QRectF rectF = QRectF(0.35, 0.4, 0.3, 0.04);
    int x = rectF.left() * SCREEN_WIDTH;
    int y = rectF.top() * SCREEN_HEIGHT;
    int width = rectF.width() * SCREEN_WIDTH;
    int height = rectF.height() * SCREEN_HEIGHT;
    m_serverWaitingLabel->setGeometry(x, y, width, height);
    m_serverWaitingLabel->setText(QString(u8"等待其他玩家加入房间......"));
    m_serverWaitingLabel->setFont(font);

    // 设置服务器IP地址标签样式
    m_ipLabel = new QLabel(this);
    rectF = QRectF(0.35, 0.45, 0.3, 0.16);
    x = rectF.left() * SCREEN_WIDTH;
    y = rectF.top() * SCREEN_HEIGHT;
    width = rectF.width() * SCREEN_WIDTH;
    height = rectF.height() * SCREEN_HEIGHT;
    m_ipLabel->setGeometry(x, y, width, height);
    m_ipLabel->setText(QString(u8"服务器IP地址：\n"));
    m_ipLabel->setFont(font);
}

QStringList Server::getLocalIPs()
{
    QStringList ips;
    const QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
    for (const QNetworkInterface& iface : interfaces) {
        // 跳过未启用的和回环接口
        if (!(iface.flags() & QNetworkInterface::IsUp)) continue;
        if (iface.flags() & QNetworkInterface::IsLoopBack) continue;

        const QList<QNetworkAddressEntry> entries = iface.addressEntries();
        for (const QNetworkAddressEntry& entry : entries) {
            const QHostAddress& addr = entry.ip();
            if (addr.protocol() == QAbstractSocket::IPv4Protocol && !addr.isLoopback()) {
                ips << addr.toString();
            }
        }
    }
    return ips;
}