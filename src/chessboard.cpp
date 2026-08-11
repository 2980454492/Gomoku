#include "chessboard.h"
#include <qlabel.h>

ChessBoard::ChessBoard(QWidget* parent)
	: QWidget(parent)
    , m_isCurrentPlayerBlack(true)
{
	setupUi();
    connectSignals();
}

int ChessBoard::isGameOver(int x, int y, Qt::GlobalColor color)
{
    // 分别指向上方、右上方、右方、右下方
    int dx[4] = { 0,1,1,1 };
    int dy[4] = { -1,-1,0,1 };

    for (int i = 0; i < 4; i++)
    {
        int count = 1; // 记录与之相连的棋子数量
        for (int direction : {1, -1})
        {
            for (int step = 1; step < 5; step++)
            {
                int xx = x + dx[i] * step * direction, yy = y + dy[i] * step * direction;
                // 超出棋盘边界
                if (xx < 0 || xx >= GRID_COUNT || yy < 0 || yy >= GRID_COUNT)
                    break;
                // 颜色不相同
                else if (m_chessBoard[xx][yy] != color)
                    break;
                count++;
                if (count >= 5)
                {
                    return color;
                }
            }
        }
    }
    return OverType::NotWin;
}

SettingsType ChessBoard::getSettingsType() const
{
    return m_settingsType;
}

bool ChessBoard::getIsBlack() const
{
    return m_isCurrentPlayerBlack;
}

void ChessBoard::setSettingsType(SettingsType settingsType)
{
    this->m_settingsType = settingsType;
}

void ChessBoard::onRegretButtonClicked()
{
    // 在联机时有一方悔棋，不是自己的棋则忽略
    if (m_settingsType == SettingsType::OnlineTwoServerGame && m_isCurrentPlayerBlack ||
        m_settingsType == SettingsType::OnlineTwoClientGame && !m_isCurrentPlayerBlack)
    {
        // 显示不能悔棋标签
        m_cannotRegretLabel->show();
        QTimer::singleShot(2000, this, [this]() {
            m_cannotRegretLabel->hide();
            });
        return;
    }

    onRegret();
    emit regretButtonClicked();
}

void ChessBoard::onStopButtonClicked()
{
    clearChess();
    emit stopButtonClicked();
}

void ChessBoard::onMove(int x, int y, Qt::GlobalColor color)
{
    // 计算落子的实际坐标（棋盘交叉点）
    QPoint* actualPoint = new QPoint(calculateActualPoint(QPoint(x, y)));

    // 检查该位置是否已有棋子
    for (const auto& pair : m_chessPieceList)
    {
        if (pair.first->x() == actualPoint->x() && pair.first->y() == actualPoint->y())
        {
            delete actualPoint;
            return;
        }
    }

    // 更新棋子列表和棋盘状态
    m_chessPieceList.append({ actualPoint, color });
    m_chessBoard[x][y] = color;

    // 更换下一个棋子的颜色
    m_isCurrentPlayerBlack = !m_isCurrentPlayerBlack;

    // 刷新棋盘
    update();

    // 判断游戏是否结束
    int res = isGameOver(x, y, color);
    if (res != OverType::NotWin)
    {
        emit gameOver(res);
    }
    else if (m_chessPieceList.size() == GRID_COUNT * GRID_COUNT)
    {
        emit gameOver(OverType::Draw);
    }
}

void ChessBoard::onRegret()
{
    // 获取悔棋棋子的序号
    int idx = m_chessPieceList.size() - 1;
    if (idx < 0)
        return;

    // 计算悔棋棋子的实际坐标和网格坐标
    QPoint* actualPoint = m_chessPieceList[idx].first;
    QPoint gridPoint = calculateGridPoint(*actualPoint);

    m_chessPieceList.pop_back();
    m_chessBoard[gridPoint.x()][gridPoint.y()] = Qt::gray;
    delete actualPoint;
    m_isCurrentPlayerBlack = !m_isCurrentPlayerBlack;
    update();
}

void ChessBoard::onDisconnect()
{
    // 显示断开连接标签
    m_disconnectedLabel->show();
    QTimer::singleShot(2000, this, [this]() {
        m_disconnectedLabel->hide();
        });
}

void ChessBoard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true); // 开启抗锯齿，让线条更平滑

    // 绘制棋盘背景
    QBrush brush(Qt::yellow);
    painter.setBrush(brush);
    painter.drawRect(m_boardTopLeftX, m_boardTopLeftY, m_chessBoardSize, m_chessBoardSize);

    brush.setColor(Qt::black);
    painter.setBrush(brush);

    QPen pen;
    pen.setColor(Qt::black);       // 线条颜色
    pen.setWidth(2);               // 线条宽度
    pen.setStyle(Qt::SolidLine);   // 实线样式
    painter.setPen(pen);

    // 绘制横向线条
    for (int i = 0; i < GRID_COUNT; i++)
    {
        int rectY = m_boardTopLeftY + i * m_gridSize; // 每条竖线的y坐标
        painter.drawLine(
            QPoint(m_boardTopLeftX, rectY),
            QPoint(m_boardTopLeftX + m_chessBoardSize, rectY)
        );
    }

    // 绘制纵向线条
    for (int i = 0; i < GRID_COUNT; i++)
    {
        int rectX = m_boardTopLeftX + i * m_gridSize; // 每条竖线的x坐标
        painter.drawLine(
            QPoint(rectX, m_boardTopLeftY),
            QPoint(rectX, m_boardTopLeftY + m_chessBoardSize)
        );
    }

    // 绘制棋盘中心点和星位
    painter.setPen(pen);
    QVector<QPoint> points = {
        QPoint(m_boardTopLeftX + m_gridSize * 7, m_boardTopLeftY + m_gridSize * 7),
        QPoint(m_boardTopLeftX + m_gridSize * 3, m_boardTopLeftY + m_gridSize * 3),
        QPoint(m_boardTopLeftX + m_gridSize * 3, m_boardTopLeftY + m_gridSize * 11),
        QPoint(m_boardTopLeftX + m_gridSize * 11, m_boardTopLeftY + m_gridSize * 3),
        QPoint(m_boardTopLeftX + m_gridSize * 11, m_boardTopLeftY + m_gridSize * 11),
    };
    int radius = 4;
    for (const QPoint& p : points)
    {
        painter.drawEllipse(p, radius, radius);
    }

    // 绘制棋子
    for (QPair<QPoint*, Qt::GlobalColor> &pair : m_chessPieceList)
    {
        painter.setBrush(pair.second);
        radius = m_chessPieceSize / 2;

        painter.drawEllipse(*pair.first, radius, radius);
    }

    // 绘制提示标签
    if (m_settingsType == SettingsType::LocalTwoGame)
    {
        // 本地双人对战
        if (m_isCurrentPlayerBlack)
            m_whoPlayLabel->setText(QString(u8"轮到黑棋落子"));
        else
            m_whoPlayLabel->setText(QString(u8"轮到白棋落子"));
    }
    else if (m_settingsType == SettingsType::OnlineTwoServerGame)
    {
        // 房间创建者（黑棋）
        if (m_isCurrentPlayerBlack)
            m_whoPlayLabel->setText(QString(u8"轮到您了！"));
        else
            m_whoPlayLabel->setText(QString(u8"等待对方落子......"));
    }
    else if (m_settingsType == SettingsType::OnlineTwoClientGame)
    {
        // 加入房间者（黑棋）
        if (m_isCurrentPlayerBlack)
            m_whoPlayLabel->setText(QString(u8"等待对方落子......"));
        else
            m_whoPlayLabel->setText(QString(u8"轮到您了！"));
    }
}

void ChessBoard::mousePressEvent(QMouseEvent* event)
{
    // 只处理单击左键
    if (event->button() != Qt::LeftButton)
    {
        return;
    }

    // 获取点击位置（相对于棋盘控件的坐标）
    QPoint clickPos = event->pos();

    // 判断点击是否在棋盘有效区域内（排除边缘外的点击）
    if (clickPos.x() < m_boardTopLeftX || clickPos.x() > m_boardTopLeftX + m_chessBoardSize ||
        clickPos.y() < m_boardTopLeftY || clickPos.y() > m_boardTopLeftY + m_chessBoardSize)
    {
        return;
    }

    // 在联机时有一方连续下多个棋子，则忽略该按键
    if (m_settingsType == SettingsType::OnlineTwoServerGame && !m_isCurrentPlayerBlack ||
        m_settingsType == SettingsType::OnlineTwoClientGame && m_isCurrentPlayerBlack)
    {
        return;
    }

    // 计算落子的颜色和棋盘状态
    Qt::GlobalColor color = Qt::white;
    if (m_settingsType == SettingsType::LocalTwoGame && m_isCurrentPlayerBlack || m_settingsType == SettingsType::OnlineTwoServerGame)
    {
        // 1. 本地双人对战论黑棋落子
        // 2. 联机双人对战创建房间者
        color = Qt::black;
    }

    // 计算点击位置对应的网格坐标（行、列）
    QPoint gridPoint = calculateGridPoint(clickPos);
    int x = gridPoint.x();
    int y = gridPoint.y();

    // 处理落子逻辑
    onMove(x, y, color);

    // 判断是否为联机模式，是则发送落子信息
    if (m_settingsType == SettingsType::OnlineTwoServerGame || m_settingsType == SettingsType::OnlineTwoClientGame)
    {
        emit sendMove(x, y, color); // 发射信号
    }
}

void ChessBoard::setupUi()
{
    this->setFixedSize(SCREEN_WIDTH, SCREEN_HEIGHT);

    m_gridSize = qMin(SCREEN_WIDTH, SCREEN_HEIGHT) * 0.9 / GRID_COUNT; // 一个格子的大小
    m_chessBoardSize = m_gridSize * (GRID_COUNT - 1);      // 棋盘大小
    m_chessPieceSize = m_gridSize - 5;     // 棋子大小

    // 计算棋盘左上角顶点坐标
    QPointF pointF = QPointF(0.1, 0.05);
    m_boardTopLeftX = pointF.x() * SCREEN_WIDTH;
    m_boardTopLeftY = pointF.y() * SCREEN_HEIGHT;

    QFont font = QFont(GOMOKU_CHINESE_FONT, 15);
    font.setBold(true);

    // 设置悔棋按钮样式
    m_regretButton = new QPushButton(this);
    QRectF rectF = QRectF(0.8, 0.7, 0.16, 0.06);
    int x = rectF.left() * SCREEN_WIDTH;
    int y = rectF.top() * SCREEN_HEIGHT;
    int width = rectF.width() * SCREEN_WIDTH;
    int height = rectF.height() * SCREEN_HEIGHT;
    m_regretButton->setGeometry(x, y, width, height);
    m_regretButton->setText(QString(u8"悔棋"));
    m_regretButton->setFont(font);

    // 设置结束按钮样式
    m_stopButton = new QPushButton(this);
    rectF = QRectF(0.8, 0.8, 0.16, 0.06);
    x = rectF.left() * SCREEN_WIDTH;
    y = rectF.top() * SCREEN_HEIGHT;
    width = rectF.width() * SCREEN_WIDTH;
    height = rectF.height() * SCREEN_HEIGHT;
    m_stopButton->setGeometry(x, y, width, height);
    m_stopButton->setText(QString(u8"结束游戏"));
    m_stopButton->setFont(font);

    // 设置提示轮到谁落子的标签样式
    m_whoPlayLabel = new QLabel(this);
    rectF = QRectF(0.75, 0.4, 0.25, 0.06);
    x = rectF.left() * SCREEN_WIDTH;
    y = rectF.top() * SCREEN_HEIGHT;
    width = rectF.width() * SCREEN_WIDTH;
    height = rectF.height() * SCREEN_HEIGHT;
    m_whoPlayLabel->setGeometry(x, y, width, height);
    m_whoPlayLabel->setFont(font);
    m_whoPlayLabel->setAlignment(Qt::AlignCenter);

    // 设置提示轮到谁落子的标签样式
    m_cannotRegretLabel = new QLabel(this);
    rectF = QRectF(0.75, 0.5, 0.25, 0.06);
    x = rectF.left() * SCREEN_WIDTH;
    y = rectF.top() * SCREEN_HEIGHT;
    width = rectF.width() * SCREEN_WIDTH;
    height = rectF.height() * SCREEN_HEIGHT;
    m_cannotRegretLabel->setGeometry(x, y, width, height);
    m_cannotRegretLabel->setText(QString(u8"不能悔棋！"));
    m_cannotRegretLabel->setFont(font);
    m_cannotRegretLabel->setAlignment(Qt::AlignCenter);
    m_cannotRegretLabel->hide();

    // 设置提示轮到谁落子的标签样式
    m_disconnectedLabel = new QLabel(this);
    rectF = QRectF(0.75, 0.6, 0.25, 0.06);
    x = rectF.left() * SCREEN_WIDTH;
    y = rectF.top() * SCREEN_HEIGHT;
    width = rectF.width() * SCREEN_WIDTH;
    height = rectF.height() * SCREEN_HEIGHT;
    m_disconnectedLabel->setGeometry(x, y, width, height);
    m_disconnectedLabel->setText(QString(u8"对方已掉线......"));
    m_disconnectedLabel->setFont(font);
    m_disconnectedLabel->setAlignment(Qt::AlignCenter);
    m_disconnectedLabel->hide();
}

void ChessBoard::connectSignals()
{
    connect(m_regretButton, &QPushButton::clicked, this, &ChessBoard::onRegretButtonClicked);
    connect(m_stopButton, &QPushButton::clicked, this, &ChessBoard::onStopButtonClicked);
}

QPoint ChessBoard::calculateGridPoint(QPoint actualPoint)
{
    int col = qRound((actualPoint.x() - m_boardTopLeftX) / (double)m_gridSize);
    int row = qRound((actualPoint.y() - m_boardTopLeftY) / (double)m_gridSize);

    col = qBound(0, col, GRID_COUNT - 1);
    row = qBound(0, row, GRID_COUNT - 1);

    return QPoint(col, row);
}

QPoint ChessBoard::calculateActualPoint(QPoint gridPoint)
{
    int col = gridPoint.x();
    int row = gridPoint.y();
    return QPoint(m_boardTopLeftX + col * m_gridSize, m_boardTopLeftY + row * m_gridSize);
}

void ChessBoard::clearChess()
{
    for (QPair<QPoint*, Qt::GlobalColor>& pair : m_chessPieceList)
    {
        delete pair.first;
    }
    m_chessPieceList.clear();

    for (int i = 0; i < GRID_COUNT; i++)
    {
        for (int j = 0; j < GRID_COUNT; j++)
        {
            m_chessBoard[i][j] = Qt::GlobalColor::gray;
        }
    }

    m_isCurrentPlayerBlack = true;
}