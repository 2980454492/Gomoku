#pragma once

#include "global.h"
#include <QWidget>
#include <QApplication>

class Settings : public QWidget
{
	Q_OBJECT

public:
	Settings(QWidget* parent = nullptr);

signals:
	void localTwoButtonClicked();
	void createRoomButtonClicked();
	void joinRoomButtonClicked();

public slots:
	void onLocalTwoButtonClicked();
	void onOnlineTwoButtonClicked();
	void onExitButtonClicked();
	void onCreateRoomButtonClicked();
	void onJoinRoomButtonClicked();
	void onReturnButtonClicked();

private:
	void setupUi();
	void connectSignals();

private:
	QPushButton* m_localTwoPlayerButton;   // 本地双人对战的开始按钮
	QPushButton* m_onlineTwoPlayerButton;  // 联机双人对战的开始按钮
	QPushButton* m_exitButton;             // 退出游戏按钮
	QPushButton* m_createRoomButton;       // 创建房间按钮
	QPushButton* m_joinRoomButton;         // 加入房间按钮
	QPushButton* m_returnToMainButton;     // 返回主界面按钮
};