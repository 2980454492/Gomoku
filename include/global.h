#pragma once

#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QColor>
#include <QTimer>
#include <QFont>

// 跨平台中文字体：Windows 用 SimHei，Linux/macOS 用 Noto Sans CJK SC
#ifdef _WIN32
#define GOMOKU_CHINESE_FONT "SimHei"
#elif defined(__APPLE__)
#define GOMOKU_CHINESE_FONT "PingFang SC"
#else
#define GOMOKU_CHINESE_FONT "Noto Sans CJK SC"
#endif

namespace GomokuConfig
{
	constexpr int SCREEN_WIDTH = 1200; // 游戏界面宽度
	constexpr int SCREEN_HEIGHT = 900; // 游戏界面高度

	constexpr int GRID_COUNT = 15;   // 棋盘一行的最多的棋子数量
}
using namespace GomokuConfig;

// 游戏结束的种类
enum OverType
{
	NotWin = 0,                       // 游戏尚未结束
	Draw,                             // 平局
	BlackWin=Qt::GlobalColor::black,  // 黑棋获胜
	WhiteWin=Qt::GlobalColor::white   // 白棋获胜
};

// 游戏的设置种类
enum class SettingsType
{
	LocalTwoGame,         // 本地双人游戏
	OnlineTwoServerGame,  // 联机双人游戏服务器端
	OnlineTwoClientGame   // 联机双人游戏客户端
};