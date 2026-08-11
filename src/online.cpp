#include "online.h"

Online::Online(QWidget* parent)
    : QWidget(parent)
    , m_socket(new QTcpSocket(this))
{
    // 设置返回按钮样式
    m_returnButton = new QPushButton(this);
    QRectF rectF = QRectF(0.7, 0.7, 0.16, 0.06);
    int x = rectF.left() * SCREEN_WIDTH;
    int y = rectF.top() * SCREEN_HEIGHT;
    int width = rectF.width() * SCREEN_WIDTH;
    int height = rectF.height() * SCREEN_HEIGHT;
    m_returnButton->setGeometry(x, y, width, height);
    m_returnButton->setText(QString(u8"返回"));
    QFont font = QFont(GOMOKU_CHINESE_FONT, 15);
    font.setBold(true);
    m_returnButton->setFont(font);

    connect(m_returnButton, &QPushButton::clicked, this, &Online::onReturnButtonClicked);

    this->hide();
}

void Online::sendMove(int x, int y, Qt::GlobalColor color)
{
    QJsonObject obj;
    obj["type"] = "move";
    obj["x"] = x;
    obj["y"] = y;
    obj["color"] = (color == Qt::black) ? "black" : "white";
    sendData(obj);
}

void Online::sendRegret()
{
    QJsonObject obj;
    obj["type"] = "regret";
    sendData(obj);
}

void Online::sendDisconnect()
{
    if (m_socket && m_socket->state() == QAbstractSocket::ConnectedState) 
    {
        m_socket->disconnectFromHost();
    }
    m_socket->close();
}

void Online::onReadyRead()
{
    QByteArray data = m_socket->readAll();
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError)
    {
        qDebug() << u8"数据解析失败：" << error.errorString();
        return;
    }

    qDebug() << u8"收到数据\n";
    QJsonObject obj = doc.object();
    QString type = obj["type"].toString();
    if (type == "move")
    {
        int x = obj["x"].toInt();
        int y = obj["y"].toInt();
        QString colorStr = obj["color"].toString();
        Qt::GlobalColor color = (colorStr == "black") ? Qt::black : Qt::white;
        emit recvMove(x, y, color); // 转发落子信号给棋盘
    }
    else if (type == "regret")
    {
        emit recvRegret(); // 转发悔棋信号
    }
}

void Online::onDisconnect()
{
    emit recvDisconnect();
}

void Online::onReturnButtonClicked()
{
    this->hide();
    emit returnButtonClicked();
}

void Online::sendData(const QJsonObject& obj)
{
    // 不是处于连接状态
    if (m_socket->state() != QTcpSocket::ConnectedState)
        return;
    // Json对象转换为字节数组
    QByteArray data = QJsonDocument(obj).toJson();
    // 发送字节数据
    m_socket->write(data);
}