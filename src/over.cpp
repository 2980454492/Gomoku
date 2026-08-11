#include "over.h"

Over::Over(QWidget* parent)
	: QDialog(parent)
{
	setupUi();
	connectSignals();
}

void Over::onReturnButtonClicked()
{
	emit returnButtonClicked();
	this->hide();
}

void Over::onGameOver(int res)
{
	OverType gameResult = static_cast<OverType>(res);

	QString str = m_resultLabel->text();
	if (gameResult == OverType::BlackWin)
	{
		str = QString(u8"黑棋胜利！");
	}
	else if (gameResult == OverType::WhiteWin)
	{
		str = QString(u8"白棋胜利！");
	}
	else if (gameResult == OverType::Draw)
	{
		str = QString(u8"平局，真是不分伯仲！");
	}
	m_resultLabel->setText(str);

	this->show();
}

void Over::setupUi()
{
	QSize overSize(SCREEN_WIDTH / 3, SCREEN_HEIGHT / 3);
	this->setFixedSize(overSize);
	this->setModal(true); // 模态对话框，阻止其他窗口操作
	this->setWindowTitle(u8"游戏结束");

	QFont font = QFont(GOMOKU_CHINESE_FONT, 15);
	font.setBold(true);

	// 设置结束标签样式
	m_resultLabel = new QLabel(this);
	QRectF rectF(0.1, 0.2, 0.8, 0.3);
	int x = rectF.left() * overSize.width();
	int y = rectF.top() * overSize.height();
	int width = rectF.width() * overSize.width();
	int height = rectF.height() * overSize.height();
	m_resultLabel->setGeometry(x, y, width, height);
	m_resultLabel->setAlignment(Qt::AlignCenter);
	m_resultLabel->setFont(font);

	// 设置返回按钮样式
	m_returnButton = new QPushButton(this);
	rectF = QRectF(0.4, 0.8, 0.2, 0.1);
	x = rectF.left() * overSize.width();
	y = rectF.right() * overSize.height();
	width = rectF.width() * overSize.width();
	height = rectF.height() * overSize.height();
	m_returnButton->setGeometry(x, y, width, height);
	m_returnButton->setText(QString(u8"返回"));
	m_returnButton->setFont(font);
}

void Over::connectSignals()
{
	connect(m_returnButton, &QPushButton::clicked, this, &Over::onReturnButtonClicked);
}