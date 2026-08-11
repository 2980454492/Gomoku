#include "settings.h"

Settings::Settings(QWidget* parent)
	: QWidget(parent)
{
	setupUi();
	connectSignals();
}

void Settings::onLocalTwoButtonClicked()
{
	emit localTwoButtonClicked();
}

void Settings::onOnlineTwoButtonClicked()
{
	m_localTwoPlayerButton->hide();
	m_onlineTwoPlayerButton->hide();
	m_exitButton->hide();
	m_createRoomButton->show();
	m_joinRoomButton->show();
	m_returnToMainButton->show();
}

void Settings::onCreateRoomButtonClicked()
{
	m_localTwoPlayerButton->show();
	m_onlineTwoPlayerButton->show();
	m_exitButton->show();
	m_createRoomButton->hide();
	m_joinRoomButton->hide();
	m_returnToMainButton->hide();
	emit createRoomButtonClicked();
}

void Settings::onJoinRoomButtonClicked()
{
	m_localTwoPlayerButton->show();
	m_onlineTwoPlayerButton->show();
	m_exitButton->show();
	m_createRoomButton->hide();
	m_joinRoomButton->hide();
	m_returnToMainButton->hide();
	emit joinRoomButtonClicked();
}

void Settings::onExitButtonClicked()
{
	QApplication::quit();
}

void Settings::onReturnButtonClicked()
{
	m_localTwoPlayerButton->show();
	m_onlineTwoPlayerButton->show();
	m_exitButton->show();
	m_createRoomButton->hide();
	m_joinRoomButton->hide();
	m_returnToMainButton->hide();
}

void Settings::setupUi()
{
	this->setFixedSize(SCREEN_WIDTH, SCREEN_HEIGHT);

	QFont font = QFont(GOMOKU_CHINESE_FONT, 15);
	font.setBold(true);

	// 设置本地双人对战按钮样式
	m_localTwoPlayerButton = new QPushButton(this);
	QRectF rectF = QRectF(0.42, 0.4, 0.16, 0.06);
	int x = rectF.left() * SCREEN_WIDTH;
	int y = rectF.top() * SCREEN_HEIGHT;
	int width = rectF.width() * SCREEN_WIDTH;
	int height = rectF.height() * SCREEN_HEIGHT;
	m_localTwoPlayerButton->setGeometry(x, y, width, height);
	m_localTwoPlayerButton->setText(QString(u8"本地双人对战"));
	m_localTwoPlayerButton->setFont(font);

	// 设置联机双人对战按钮样式
	m_onlineTwoPlayerButton = new QPushButton(this);
	rectF = QRectF(0.42, 0.5, 0.16, 0.06);
	x = rectF.left() * SCREEN_WIDTH;
	y = rectF.top() * SCREEN_HEIGHT;
	width = rectF.width() * SCREEN_WIDTH;
	height = rectF.height() * SCREEN_HEIGHT;
	m_onlineTwoPlayerButton->setGeometry(x, y, width, height);
	m_onlineTwoPlayerButton->setText(QString(u8"联机双人对战"));
	m_onlineTwoPlayerButton->setFont(font);

	// 设置退出按钮样式
	m_exitButton = new QPushButton(this);
	rectF = QRectF(0.42, 0.6, 0.16, 0.06);
	x = rectF.left() * SCREEN_WIDTH;
	y = rectF.top() * SCREEN_HEIGHT;
	width = rectF.width() * SCREEN_WIDTH;
	height = rectF.height() * SCREEN_HEIGHT;
	m_exitButton->setGeometry(x, y, width, height);
	m_exitButton->setText(QString(u8"退出"));
	m_exitButton->setFont(font);

	// 设置创建房间按钮样式
	m_createRoomButton = new QPushButton(this);
	rectF = QRectF(0.25, 0.45, 0.2, 0.1);
	x = rectF.left() * SCREEN_WIDTH;
	y = rectF.top() * SCREEN_HEIGHT;
	width = rectF.width() * SCREEN_WIDTH;
	height = rectF.height() * SCREEN_HEIGHT;
	m_createRoomButton->setGeometry(x, y, width, height);
	m_createRoomButton->setText(QString(u8"创建房间"));
	m_createRoomButton->setFont(font);
	m_createRoomButton->hide();

	// 设置加入房间按钮样式
	m_joinRoomButton = new QPushButton(this);
	rectF = QRectF(0.55, 0.45, 0.2, 0.1);
	x = rectF.left() * SCREEN_WIDTH;
	y = rectF.top() * SCREEN_HEIGHT;
	width = rectF.width() * SCREEN_WIDTH;
	height = rectF.height() * SCREEN_HEIGHT;
	m_joinRoomButton->setGeometry(x, y, width, height);
	m_joinRoomButton->setText(QString(u8"加入房间"));
	m_joinRoomButton->setFont(font);
	m_joinRoomButton->hide();

	// 设置返回按钮样式
	m_returnToMainButton = new QPushButton(this);
	rectF = QRectF(0.7, 0.7, 0.16, 0.06);
	x = rectF.left() * SCREEN_WIDTH;
	y = rectF.top() * SCREEN_HEIGHT;
	width = rectF.width() * SCREEN_WIDTH;
	height = rectF.height() * SCREEN_HEIGHT;
	m_returnToMainButton->setGeometry(x, y, width, height);
	m_returnToMainButton->setText(QString(u8"返回"));
	m_returnToMainButton->setFont(font);
	m_returnToMainButton->hide();
}

void Settings::connectSignals()
{
	connect(m_localTwoPlayerButton, &QPushButton::clicked, this, &Settings::onLocalTwoButtonClicked);
	connect(m_onlineTwoPlayerButton, &QPushButton::clicked, this, &Settings::onOnlineTwoButtonClicked);
	connect(m_exitButton, &QPushButton::clicked, this, &Settings::onExitButtonClicked);
	connect(m_createRoomButton, &QPushButton::clicked, this, &Settings::onCreateRoomButtonClicked);
	connect(m_joinRoomButton, &QPushButton::clicked, this, &Settings::onJoinRoomButtonClicked);
	connect(m_returnToMainButton, &QPushButton::clicked, this, &Settings::onReturnButtonClicked);
}