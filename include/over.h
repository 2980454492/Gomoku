#pragma once

#include "global.h"
#include <QDialog>
#include <QLabel>
#include <QPushButton>

class Over : public QDialog
{
	Q_OBJECT

public:
	Over(QWidget* parent = nullptr);

signals:
	void returnButtonClicked();

public slots:
	void onReturnButtonClicked();
	void onGameOver(int res);

private:
	void setupUi();
	void connectSignals();

private:
	QLabel* m_resultLabel;
	QPushButton* m_returnButton;
};