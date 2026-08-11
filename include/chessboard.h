#pragma once

#include "global.h"
#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QVector>

class ChessBoard : public QWidget
{
	Q_OBJECT

public:
	ChessBoard(QWidget* parent = nullptr);

	SettingsType getSettingsType() const;
	bool getIsBlack() const;
	void setSettingsType(SettingsType settingsType);

	int isGameOver(int x, int y, Qt::GlobalColor color); //判断游戏是否结束以及结束的种类

signals:
	void regretButtonClicked();
	void stopButtonClicked();

	void sendMove(int x, int y, Qt::GlobalColor color); // 发送落子信息
	void gameOver(int res);

public slots:
	void onRegretButtonClicked();
	void onStopButtonClicked();

	void onMove(int x, int y, Qt::GlobalColor color); // 处理落子逻辑
	void onRegret();      // 处理悔棋逻辑
	void onDisconnect();  // 处理断开连接逻辑

protected:
	void paintEvent(QPaintEvent* event) override;
	void mousePressEvent(QMouseEvent* event) override;
	void clearChess();

private:
	void setupUi();
	void connectSignals();
	QPoint calculateGridPoint(QPoint actualPoint);  // 根据实际坐标计算网格坐标
	QPoint calculateActualPoint(QPoint gridPoint);  // 根据网格坐标计算实际坐标

private:
	QVector<QPair<QPoint*, Qt::GlobalColor>> m_chessPieceList;  // 棋子列表（按先后顺序）
	Qt::GlobalColor m_chessBoard[GRID_COUNT][GRID_COUNT];       // 棋盘数组（按网格位置，用灰色来代表没有棋子）
	int m_chessBoardSize, m_gridSize, m_chessPieceSize;         // 棋盘大小，棋盘格子大小，棋子大小
	int m_boardTopLeftX, m_boardTopLeftY;                       // 棋盘的左上角顶点坐标                     
	SettingsType m_settingsType;           // 游戏设置的状态，决定棋盘的显示
	bool m_isCurrentPlayerBlack;           // 目前落子是否为黑色

	QPushButton* m_regretButton;     // 悔棋按钮
	QPushButton* m_stopButton;       // 结束游戏按钮
	QLabel* m_whoPlayLabel;          // 提示轮到谁落子的标签
	QLabel* m_cannotRegretLabel;     // 提示不能悔棋操作的标签
	QLabel* m_disconnectedLabel;     // 提示对方掉线的标签
};