#pragma once
#include <QObject>
#include <QGraphicsScene>
#include <QList>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include "BlueprintPin.h"

/*
- 网格背景。
- 鼠标滚轮缩放。
- 鼠标中键平移。
- 框选节点。
- 拖入节点。
- 节点连线交互。
*/
class BlueprintScene  : public QGraphicsScene
{
	Q_OBJECT

public:
	explicit BlueprintScene(QObject* parent = nullptr);
	~BlueprintScene();
	//======网格样式==========
	void setgridSize(qreal size);//设置网格大小
	void setgridColor(const QColor& color);//设置网格颜色
	qreal getgridSize();//获取网格大小
	//========
	void addBlueprintNode();
	void removeBlueprintNode();
protected:
	// 重写绘制背景，实现网格
	void drawBackground(QPainter* painter, const QRectF& rect) override;

private:
	//test
	void printNodeInfo(const QString& nodeName, const NodeType& nodeType, const QPointF& scenePos);
	void printPinInfo(const QString& nodeName, const int& pinId, const QString& pinName, const PinType& pinType, const QPointF& scenePos);
private:
	qreal _gridSize;
	QColor _gridColor;
	QColor _backgroundColor;

	//QList<BlueprintNode*> m_nodes;
	//QList<BlueprintConnection*> m_connections;
};
