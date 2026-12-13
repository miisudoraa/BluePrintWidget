#pragma once
/*=======================================
		整个蓝图编辑器窗口
========================================*/
#include <QWidget>
#include <QSplitter>
#include <QGraphicsView>
#include "BlueprintScene.h"

class BluePrintEditorWidget  : public QWidget
{
	Q_OBJECT

public:
	BluePrintEditorWidget(QWidget *parent = nullptr);
	~BluePrintEditorWidget();
private:
	BlueprintScene* _scene;	//蓝图场景
	QSplitter* _splitter;	//分割器
	QGraphicsView* _view;	//蓝图场景
};
