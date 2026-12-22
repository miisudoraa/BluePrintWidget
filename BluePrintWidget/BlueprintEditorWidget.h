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
protected:
	//事件过滤器
	bool eventFilter(QObject* watched, QEvent* event) override;   // shift + 滚轮缩放
private:
	//以鼠标位置为锚点缩放
	void zoomAtCursor(int delta);
private:
	BlueprintScene* _scene;	//蓝图场景
	QSplitter* _splitter;	//分割器
	QGraphicsView* _view;	//视图场景

	qreal _scale = 1.0;       //当前缩放倍数（自己记，用来卡上下限）
	static constexpr qreal kMinScale = 0.2;   //最小缩放
	static constexpr qreal kMaxScale = 4.0;   //最大缩放
	static constexpr qreal kZoomStep = 1.15;  //每格滚轮的缩放比
};
