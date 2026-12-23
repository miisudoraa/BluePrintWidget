#include "BlueprintScene.h"
#include "BlueprintNode.h"
#include <QDebug>
BlueprintScene::BlueprintScene(QObject* parent)
	:QGraphicsScene(parent), _gridSize(20.0),_gridColor(QColor(60,60,60,120)),_backgroundColor(QColor(45, 45, 48))
{
	// 设置场景范围，避免无限滚动
	setSceneRect(-5000, -5000, 10000, 10000);
	// ============= 测试节点（接数据层前可删） =============
	addBlueprintNode(NodeType::Function, QStringLiteral("Event Begin Play"), QPointF(-200, -100));
	addBlueprintNode(NodeType::Function, QStringLiteral("Add Two Ints"), QPointF(60, -100));
	addBlueprintNode(NodeType::Branch, QStringLiteral("Is Valid"), QPointF(-200, 160));
	addBlueprintNode(NodeType::Variable, QStringLiteral("Player HP"), QPointF(60, 160));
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
* @brief 添加节点
* @param type 节点类型
* @param name 节点名
* @param scenePos 节点创建位置
* @return node 当前节点
*/
BlueprintNode* BlueprintScene::addBlueprintNode(NodeType type, const QString& name, const QPointF& scenePos)
{
	BlueprintNode* node = new BlueprintNode(type, name);
	node->setPos(scenePos);
	addItem(node);
	connect(node, &BlueprintNode::pinPressed, this, &BlueprintScene::onPinPressed);
	connect(node, &BlueprintNode::nodeMoved, this, &BlueprintScene::onNodeMoved);
	connect(node, &BlueprintNode::pinsChanged, this, &BlueprintScene::onNodeMoved);
	// 调试打印
	connect(node, QOverload<const QString&, const NodeType&, const QPointF&>::of(&BlueprintNode::clicked),this, &BlueprintScene::printNodeInfo);
	connect(node, QOverload<const QString&, const int&, const QString&, const PinType&, const QPointF&>::of(&BlueprintNode::clicked),this, &BlueprintScene::printPinInfo);
	return node;
}

/*
* @brief 移除节点
* @param node 节点
* @return
*/
void BlueprintScene::removeBlueprintNode(BlueprintNode* node)
{
	if (!node) return;
	//移除节点连带移除已经绘制好的连线
	for (int i = _connections.size() - 1; i >= 0; i--)
	{
		BlueprintConnection* c = _connections[i];
		if (c->sourceRef().node == node || c->targetRef().node == node)
		{
			_connections.removeAt(i);
			removeItem(c);
			delete c;
		}
	}
	if (_pendingStart.node == node)
		dropPending();
	removeItem(node);
	delete node;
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


/*
* @brief 鼠标移动：更新预览线自由端并做落点着色
* @param event 鼠标移动事件
* @return
*/
void BlueprintScene::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
{
	if (_pendingLine && _pendingLine->isPending())
	{
		const QPointF pos = event->scenePos();
		_pendingLine->updatePendingEnd(pos);//实时更新绘制终点
		const PinRef target = pinAt(pos);
		const bool ok = target.isValid() && canConnect(_pendingStart, target);
		_pendingLine->setColor(ok ? _pendingColor : QColor("#EF4444")); // 非法落点变红
	}
	QGraphicsScene::mouseMoveEvent(event);
}

/*
* @brief 鼠标释放：落点合法则成形，否则丢弃预览线
* @param event 鼠标释放事件
* @return
*/
void BlueprintScene::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
	if (_pendingLine && _pendingLine->isPending() && event->button() == Qt::LeftButton)
	{
		BlueprintConnection* conn = _pendingLine;
		_pendingLine = nullptr;

		const PinRef target = pinAt(event->scenePos());
		if (target.isValid()&&canConnect(_pendingStart,target))
		{
			//松开鼠标左键时，命中引脚
			//设置为一进一出(不排除从输入引脚连线到输出引脚)
			const PinRef& outRef = _pendingStart.isOutput ? _pendingStart : target;
			const PinRef& inRef = _pendingStart.isOutput ? target : _pendingStart;

			removeConnectionsAt(inRef);
			conn->setColor(_pendingColor);      // 还原引脚色（去掉红色警示）
			conn->setEndpoints(outRef.node, outRef.isOutput, outRef.index,inRef.node, inRef.isOutput, inRef.index);
			_connections.append(conn);
		}
		else
		{
			removeItem(conn);
			delete conn;                        // 落空 → 丢弃
		}
		_pendingStart = PinRef();
	}
	QGraphicsScene::mouseReleaseEvent(event);
}

/*
* @brief 引脚按下：创建预览连线
* @param node 节点
* @param isOutput 是否输出引脚
* @param pinIndex 引脚索引
* @param scenePos 按下位置
* @return
*/
void BlueprintScene::onPinPressed(BlueprintNode* node, bool isOutput, int pinIndex, const QPointF& scenePos)
{
	if (!node)
		return;
	if (_pendingLine)
		return;
	_pendingStart = PinRef{ node, isOutput, pinIndex };
	_pendingColor = node->pinColor(isOutput, pinIndex);
	_pendingLine = new BlueprintConnection;
	_pendingLine->setZValue(-1);
	_pendingLine->setAcceptedMouseButtons(Qt::NoButton);
	addItem(_pendingLine);
	_pendingLine->startPending(node,isOutput,pinIndex,_pendingColor);
	_pendingLine->updatePendingEnd(scenePos);
}

/*
* @brief 节点移动/引脚重排后刷新所有连线
* @param
* @return
*/
void BlueprintScene::onNodeMoved()
{
	for (auto* c : _connections)
		if (c) c->refresh();
}

/*
* @brief 场景坐标 → 命中的引脚引用
* @param scenePos 场景坐标
* @return 引脚引用，未命中返回无效引用
*/
PinRef BlueprintScene::pinAt(const QPointF& scenePos) const
{
	const QList<QGraphicsItem*> hits = items(scenePos);
	for (auto* item : hits)
	{
		auto* n = dynamic_cast<BlueprintNode*> (item);
		if (!n)continue;
		bool isOut = false;
		int idx = -1;
		if (n->hitPin(scenePos, isOut, idx))//引脚命中检测
			return PinRef{ n,isOut,idx };
	}
	return PinRef();
}

/*
* @brief 连线合法性校验
* @param a 引脚A
* @param b 引脚B
* @return true 可连 false 不可连
* 规则：1) 不同节点 2) 一进一出 3) 执行流只连执行流；数据引脚同类型或任一端 Any
*/
bool BlueprintScene::canConnect(const PinRef& a, const PinRef& b) const
{
	if (!a.isValid() || !b.isValid())return false;
	if (a.node == b.node) return false;//避免自己连自己？(以后函数出现递归后再修改？)
	if (a.isOutput == b.isOutput) return false;//避免输出连接输出
	
	int idA = -1,idB = -1;
	QString nameA, nameB;
	PinType typeA = PinType::Any, typeB = PinType::Any;
	if (!a.node->pinInfo(a.isOutput, a.index, idA, nameA, typeA)) return false;
	if (!b.node->pinInfo(b.isOutput, b.index, idB, nameB, typeB)) return false;
	if (typeA == PinType::Execution || typeB == PinType::Execution)
		return typeA == typeB;                  // 执行流不兼容任何数据类型
	return typeA == typeB || typeA == PinType::Any || typeB == PinType::Any;
}

/*
* @brief 断开某引脚上的所有连线
* @param ref 引脚引用
* @return
*/
void BlueprintScene::removeConnectionsAt(const PinRef& ref)
{
	if (!ref.isValid()) return;
	for (int i = _connections.size() - 1; i >= 0; --i)
	{
		BlueprintConnection* c = _connections[i];
		if (c->connectsPin(ref.node, ref.isOutput, ref.index))
		{
			_connections.removeAt(i);
			removeItem(c);
			delete c;
		}
	}
}
/*
* @brief 丢弃预览连线
* @param
* @return
*/
void BlueprintScene::dropPending()
{
	if (!_pendingLine)
		return;
	removeItem(_pendingLine);
	delete _pendingLine;
	_pendingLine = nullptr;
	_pendingStart = PinRef();
}

void BlueprintScene::printNodeInfo(const QString& nodeName, const NodeType& nodeType, const QPointF& scenePos)
{
	qDebug()<<QString::fromUtf8("当前节点: %1, 类型: %2, 位置: %3").arg(nodeName).arg(static_cast<int>(nodeType)).arg(scenePos.x())<<scenePos.y();	
}

void BlueprintScene::printPinInfo(const QString& nodeName, const int& pinId, const QString& pinName, const PinType& pinType, const QPointF& scenePos)
{
	qDebug() << QString::fromUtf8("当前节点: %1, 引脚ID: %2, 引脚名: %3, 引脚类型: %4, 位置: %5").arg(nodeName).arg(pinId).arg(pinName).arg(static_cast<int>(pinType)).arg(scenePos.x()) << scenePos.y();
}
