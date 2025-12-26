#pragma once

#include "global.h"
#include "settings.h"
#include "chessboard.h"
#include "over.h"
#include "online.h"
#include "server.h"
#include "client.h"

#include <QMainWindow>

class MainWindow : public QMainWindow
{
	Q_OBJECT
	
public:
	MainWindow(QWidget* parent = nullptr);

public slots:
	// 设置中的点击按钮
	void onLocalTwoButtonClicked();
	void onCreateRoomButtonClicked();
	void onJoinRoomButtonClicked();
	void onStopButtonClicked();

	void onConnected(); // 联机对战连接成功
	void onSendMove(int x, int y, Qt::GlobalColor color); // 联机对战发送落子信息
	void onSendRegret();  // 联机对战发送后悔信息

private:
	void setupUi();
	void connectSignals();

private:
	Settings* m_settings;
	ChessBoard* m_chessBoard;
	Over* m_over;
	Server* m_server;
	Client* m_client;
};