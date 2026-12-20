#include "BlueprintScene.h"
#include "BlueprintNode.h"
#include <QDebug>
BlueprintScene::BlueprintScene(QObject* parent)
	:QGraphicsScene(parent), _gridSize(20.0),_gridColor(QColor(60,60,60,120)),_backgroundColor(QColor(45, 45, 48))
{
	// 设置场景范围，避免无限滚动
	setSceneRect(-5000, -5000, 10000, 10000);
	// ============= 测试节点（接数据层前可删） =============
	// 1. Event 节点（最上面）
	{
		auto* n = new BlueprintNode(NodeType::Event, QStringLiteral("Event Begin Play"));
		n->setPos(-200, -100);
		addItem(n);
		connect(n,QOverload<const QString&, const NodeType&, const QPointF&>::of(&BlueprintNode::clicked),this,&BlueprintScene::printNodeInfo);
		connect(n,QOverload<const QString&, const int&, const QString&, const PinType&, const QPointF&>::of(&BlueprintNode::clicked),this,&BlueprintScene::printPinInfo);
	}
	// 2. Function 节点
	{
		auto* n = new BlueprintNode(NodeType::Function, QStringLiteral("Add Two Ints"));
		n->setPos(60, -100);
		addItem(n);
		connect(n, QOverload<const QString&, const NodeType&, const QPointF&>::of(&BlueprintNode::clicked), this, &BlueprintScene::printNodeInfo);
		connect(n, QOverload<const QString&, const int&, const QString&, const PinType&, const QPointF&>::of(&BlueprintNode::clicked), this, &BlueprintScene::printPinInfo);
	}
	// 3. Branch 节点
	{
		auto* n = new BlueprintNode(NodeType::Branch, QStringLiteral("Is Valid"));
		n->setPos(-200, 160);
		addItem(n);
	}
	// 4. Variable 节点
	{
		auto* n = new BlueprintNode(NodeType::Variable, QStringLiteral("Player HP"));
		n->setPos(60, 160);
		addItem(n);
	}
	// ============= 测试节点 end =============
}

BlueprintScene::~BlueprintScene()
{}


/*
* @brief 设置网格大小
* @param size 网格大小
* @return 
*/
void BlueprintScene::setgridSize(qreal size)
{
	_gridSize = qMax(1.0, size);
}
/*
* @brief 设置网格颜色
* @param color 网格颜色
* @return
*/
void BlueprintScene::setgridColor(const QColor& color)
{
	_gridColor = color;
}
/*
* @brief 获取网格大小
* @param
* @return _gridSize网格大小
*/
qreal BlueprintScene::getgridSize()
{
	return _gridSize;
}
/*
* @brief 重写绘制背景
* @param painter 绘图对象
* @param rect 绘制区域
* @return
*/
void BlueprintScene::drawBackground(QPainter* painter, const QRectF& rect)
{
	painter->fillRect(rect,_backgroundColor);//填充背景色
	//计算网格范围
	qreal left = rect.left();
	qreal right = rect.right();
	qreal top = rect.top();
	qreal bottom = rect.bottom();
	//确定网格起点
	qreal firstX = qFloor(left/_gridSize) * _gridSize;
	qreal firstY = qFloor(top/_gridSize) * _gridSize;

	// ====== 次要网格 ======
	QPen minorPen(_gridColor);
	minorPen.setWidthF(1.0);
	minorPen.setCosmetic(true);
	painter->setPen(minorPen);
	for (qreal x = firstX; x <= right; x += _gridSize)
		painter->drawLine(QPointF(x, top), QPointF(x, bottom));
	for (qreal y = firstY; y <= bottom; y += _gridSize)
		painter->drawLine(QPointF(left, y), QPointF(right, y));

	// ====== 主要网格（每 5 格一条） ======
	const int majorEvery = 5;
	const qreal majorSize = _gridSize * majorEvery;
	QPen majorPen(QColor(90, 90, 90, 160));
	majorPen.setWidthF(1.5);
	majorPen.setCosmetic(true);
	painter->setPen(majorPen);
	qreal firstMajorX = qFloor(left / majorSize) * majorSize;
	qreal firstMajorY = qFloor(top  / majorSize) * majorSize;
	for (qreal x = firstMajorX; x <= right; x += majorSize)
		painter->drawLine(QPointF(x, top), QPointF(x, bottom));
	for (qreal y = firstMajorY; y <= bottom; y += majorSize)
		painter->drawLine(QPointF(left, y), QPointF(right, y));

	// ====== 坐标轴原点 ======
	QPen originPen(QColor(120, 120, 120, 200));
	originPen.setWidthF(2.0);
	originPen.setCosmetic(true);
	painter->setPen(originPen);
	painter->drawLine(QPointF(0, top),    QPointF(0, bottom));  // Y 轴
	painter->drawLine(QPointF(left, 0),   QPointF(right, 0));   // X 轴
}

void BlueprintScene::printNodeInfo(const QString& nodeName, const NodeType& nodeType, const QPointF& scenePos)
{
	qDebug()<<QString::fromUtf8("当前节点: %1, 类型: %2, 位置: %3").arg(nodeName).arg(static_cast<int>(nodeType)).arg(scenePos.x())<<scenePos.y();	
}

void BlueprintScene::printPinInfo(const QString& nodeName, const int& pinId, const QString& pinName, const PinType& pinType, const QPointF& scenePos)
{
	qDebug() << QString::fromUtf8("当前节点: %1, 引脚ID: %2, 引脚名: %3, 引脚类型: %4, 位置: %5").arg(nodeName).arg(pinId).arg(pinName).arg(static_cast<int>(pinType)).arg(scenePos.x()) << scenePos.y();
}
