#include "mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
	: QMainWindow(parent)
	, m_settings(new Settings(this))
	, m_chessBoard(new ChessBoard(this))
	, m_over(new Over(this))
	, m_server(new Server(this))
	, m_client(new Client(this))
{
	setupUi();
	connectSignals();

	m_settings->show();
	m_chessBoard->hide();
	m_server->hide();
	m_client->hide();
	m_over->hide();
}

void MainWindow::onLocalTwoButtonClicked()
{
	m_settings->hide();
	m_chessBoard->setSettingsType(SettingsType::LocalTwoGame);
	m_chessBoard->show();
}

void MainWindow::onCreateRoomButtonClicked()
{
	m_settings->hide();
	m_chessBoard->setSettingsType(SettingsType::OnlineTwoServerGame);
	m_server->show();
	m_server->start();
}

void MainWindow::onJoinRoomButtonClicked()
{
	m_settings->hide();
	m_chessBoard->setSettingsType(SettingsType::OnlineTwoClientGame);
	m_client->show();
}

void MainWindow::onStopButtonClicked()
{
	m_chessBoard->hide();
	m_settings->show();

	// 服务器端
	if (m_chessBoard->getSettingsType() == SettingsType::OnlineTwoServerGame)
	{
		m_server->sendDisconnect();
	}
	// 客户端
	else if (m_chessBoard->getSettingsType() == SettingsType::OnlineTwoClientGame)
	{
		m_client->sendDisconnect();
	}
}

void MainWindow::onConnected()
{
	m_server->hide();
	m_client->hide();
	m_chessBoard->show();
}

void MainWindow::onSendMove(int x, int y, Qt::GlobalColor color)
{
	// 服务器端
	if (m_chessBoard->getSettingsType() == SettingsType::OnlineTwoServerGame)
	{
		m_server->sendMove(x, y, color);
	}
	// 客户端
	else if (m_chessBoard->getSettingsType() == SettingsType::OnlineTwoClientGame)
	{
		m_client->sendMove(x, y, color);
	}
}

void MainWindow::onSendRegret()
{
	// 服务器端
	if (m_chessBoard->getSettingsType() == SettingsType::OnlineTwoServerGame)
	{
		m_server->sendRegret();
	}
	// 客户端
	else if (m_chessBoard->getSettingsType() == SettingsType::OnlineTwoClientGame)
	{
		m_client->sendRegret();
	}
}

void MainWindow::setupUi()
{
	QSize centralSize = QSize(SCREEN_WIDTH, SCREEN_HEIGHT);
	this->setFixedSize(centralSize);
}

void MainWindow::connectSignals()
{
	connect(m_settings, &Settings::localTwoButtonClicked, this, &MainWindow::onLocalTwoButtonClicked);
	connect(m_settings, &Settings::createRoomButtonClicked, this, &MainWindow::onCreateRoomButtonClicked);
	connect(m_settings, &Settings::joinRoomButtonClicked, this, &MainWindow::onJoinRoomButtonClicked);
	
	connect(m_chessBoard, &ChessBoard::gameOver, m_over, &Over::onGameOver);
	connect(m_chessBoard, &ChessBoard::sendMove, this,&MainWindow::onSendMove);
	connect(m_chessBoard, &ChessBoard::regretButtonClicked, this, &MainWindow::onSendRegret);
	connect(m_chessBoard, &ChessBoard::stopButtonClicked, this, &MainWindow::onStopButtonClicked);
	
	connect(m_server, &Server::connected, this, &MainWindow::onConnected);
	connect(m_server, &Server::recvMove, m_chessBoard, &ChessBoard::onMove);
	connect(m_server, &Server::recvRegret, m_chessBoard, &ChessBoard::onRegret);
	connect(m_server, &Server::recvDisconnect, m_chessBoard, &ChessBoard::onDisconnect);
	connect(m_server, &Server::returnButtonClicked, this, &MainWindow::onStopButtonClicked);
	connect(m_client, &Client::connected, this, &MainWindow::onConnected);
	connect(m_client, &Client::recvMove, m_chessBoard, &ChessBoard::onMove);
	connect(m_client, &Client::recvRegret, m_chessBoard, &ChessBoard::onRegret);
	connect(m_client, &Client::recvDisconnect, m_chessBoard, &ChessBoard::onDisconnect);
	connect(m_client, &Client::returnButtonClicked, this, &MainWindow::onStopButtonClicked);

	connect(m_over, &Over::returnButtonClicked, m_chessBoard, &ChessBoard::onStopButtonClicked);
}
