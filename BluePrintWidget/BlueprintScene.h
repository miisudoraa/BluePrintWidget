#pragma once
#include <QObject>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QList>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include "BlueprintPin.h"
#include "BlueprintConnection.h" 

/*
- 网格背景。 ok
- shift+鼠标滚轮缩放。 ok
- 框选节点。
- 拖入节点。
- 节点连线交互。 ok
*/
class BlueprintScene  : public QGraphicsScene
{
	Q_OBJECT

public:
	explicit BlueprintScene(QObject* parent = nullptr);
	~BlueprintScene();
	//======网格样式==========
	//设置背景网格大小
	void setgridSize(qreal size);
	//设置网格颜色
	void setgridColor(const QColor& color);
	//获取网格大小
	qreal getgridSize();
	//======== 节点增删 ==========
	//添加节点
	BlueprintNode* addBlueprintNode(NodeType type, const QString& name, const QPointF& scenePos);
	//移除节点
	void removeBlueprintNode(BlueprintNode* node);

protected:
	// 重写绘制背景，实现网格
	void drawBackground(QPainter* painter, const QRectF& rect) override;
	// 连线交互：拖拽中 
	void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
	// 连线交互：落地
	void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

private:
	//引脚按下
	void onPinPressed(BlueprintNode* node, bool isOutput, int pinIndex, const QPointF& scenePos);
	//引脚移动
	void onNodeMoved();
	// 场景坐标是否命中引脚
	PinRef pinAt(const QPointF& scenePos) const;
	// 业务规则
	bool canConnect(const PinRef& a, const PinRef& b) const;
	// 断开某引脚上的所有线
	void removeConnectionsAt(const PinRef& ref);      
	// 丢弃预览线
	void dropPending();
	//test
	void printNodeInfo(const QString& nodeName, const NodeType& nodeType, const QPointF& scenePos);
	void printPinInfo(const QString& nodeName, const int& pinId, const QString& pinName, const PinType& pinType, const QPointF& scenePos);
private:
	qreal _gridSize;
	QColor _gridColor;
	QColor _backgroundColor;

	//QList<BlueprintNode*> _nodes;
	QList<BlueprintConnection*> _connections;
	BlueprintConnection* _pendingLine = nullptr;  // 拖拽中的预览线（同一时刻只有一条）
	PinRef _pendingStart;// 预览线起点
	QColor _pendingColor;// 预览线合法色（引脚色）
};
