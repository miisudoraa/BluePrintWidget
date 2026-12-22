#include "BlueprintNode.h"
#include <QLinearGradient>//渐变色
#include <QGraphicsDropShadowEffect>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>

/*
* @brief 构造函数
* @param nodeType 节点类型
* @param name 节点名称
* @param parent 父节点
* @return
*/
BlueprintNode::BlueprintNode(NodeType nodeType, const QString& name, QGraphicsItem* parent)
	: QGraphicsObject(parent),_nodeId(g_nodeIdSeq), _nodeType(nodeType), _nodeName(name), _titleColor(QColor("#4A9EFF")), _bodyColor(QColor("#2D2D30")), _totalHeight(100.0), _isDraggingPin(false), _draggingPinId(-1)
{
	setFlags(ItemIsMovable | ItemIsSelectable | ItemSendsGeometryChanges);
	setAcceptHoverEvents(true);
	//初始化预设引脚
	switch (nodeType) {
	case NodeType::Event:
		addOutputPin(QStringLiteral("Out Exec"), PinType::Execution);
		addOutputPin(QStringLiteral("X"), PinType::Float);
		addOutputPin(QStringLiteral("Y"), PinType::Float);
		break;
	case NodeType::Function:
		addInputPin(QStringLiteral("In Exec"), PinType::Execution);
		addInputPin(QStringLiteral("A"), PinType::Integer);
		addInputPin(QStringLiteral("B"), PinType::Integer);
		addOutputPin(QStringLiteral("Out Exec"), PinType::Execution);
		addOutputPin(QStringLiteral("Result"), PinType::Integer);
		break;
	case NodeType::Variable:
		addOutputPin(QStringLiteral("Value"), PinType::Float);
		break;
	case NodeType::Branch:
		addInputPin(QStringLiteral("In Exec"), PinType::Execution);
		addInputPin(QStringLiteral("Condition"), PinType::Boolean);
		addOutputPin(QStringLiteral("True"), PinType::Execution);
		addOutputPin(QStringLiteral("False"), PinType::Execution);
		break;
	default:
		addInputPin(QStringLiteral("Input"), PinType::Any);
		addOutputPin(QStringLiteral("Output"), PinType::Any);
		break;
	}
	updateSize();
	auto* shadow = new QGraphicsDropShadowEffect(this);
	shadow->setBlurRadius(18);
	shadow->setOffset(2, 4);
	shadow->setColor(QColor(0, 0, 0, 160));
	setGraphicsEffect(shadow);
}

BlueprintNode::~BlueprintNode()
{}

/*
* @brief 返回节点的边界矩形
* @param
* @return 节点边界矩形
*/
QRectF BlueprintNode::boundingRect() const
{
	// 给阴影留 6px 外边距
	const qreal margin = 6.0;
	return QRectF(-margin, -margin,kNodeWidth + margin * 2,_totalHeight + margin * 2);
}

/*
* @brief 重写绘制
* @param painter 绘图对象
* @param option 绘制选项
* @param widget 小部件
* @return
*/
void BlueprintNode::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
	Q_UNUSED(widget);//避免未使用警告
	painter->save();
	painter->setRenderHint(QPainter::Antialiasing, true);//启用抗锯齿
	const qreal w = kNodeWidth;
	const qreal h = _totalHeight;
	const qreal r = kCornerRadius;
	QRectF nodeRect(0, 0, w, h);//节点矩形
	QRectF titleRect(0, 0, w, kTitleBarHeight);//标题栏矩形
	//节点主体圆角矩形
	QColor bodyBg = _bodyColor;
	QColor borderColor = (option->state & QStyle::State_Selected) ? QColor("#4A9EFF") : QColor("#3E3E42");//选中状态边框颜色
	painter->setPen(QPen(borderColor, (option->state & QStyle::State_Selected) ? 2.0 : 1.0));//设置边框颜色和宽度
	painter->setBrush(bodyBg);//设置填充颜色
	painter->drawRoundedRect(nodeRect, r, r);//绘制圆角矩形
	//去掉下方圆角
	painter->setBrush(bodyBg);
	painter->setPen(Qt::NoPen);
	painter->drawRect(QRectF(0, kTitleBarHeight, w, h - kTitleBarHeight));
	//标题栏-线性渐变
	QColor top = QColor::fromHsv(titleColorFor(_nodeType), 180, 220);
	QColor bot = top.darker(120);
	QLinearGradient grad(0, 0, 0, kTitleBarHeight);//渐变色，上下渐变
	grad.setColorAt(0, top);
	grad.setColorAt(1, bot);
	painter->setBrush(grad);
	painter->setPen(Qt::NoPen);
	painter->drawRoundedRect(titleRect, r, r);
	painter->drawRect(QRectF(0, kTitleBarHeight - r, w, r));  // 填满下方切角
	//标题文字
	painter->setPen(QColor("#FFFFFF"));
	QFont titleFont = painter->font();
	titleFont.setBold(true);//加粗
	titleFont.setPointSize(10);
	painter->setFont(titleFont);
	painter->drawText(titleRect.adjusted(12, 0, -6, 0),Qt::AlignVCenter | Qt::AlignLeft, _nodeName);
	// ---- 引脚：Input ----
	QFont pintFont = painter->font();
	pintFont.setBold(false);
	pintFont.setPointSize(9);
	painter->setFont(pintFont);
	for(const auto& pin : _inputPins)
	{
		// 绘制输入引脚
		QColor pc = pinColorFor(pin.type);
		qreal y = pin.localY; //引脚纵向位置
		painter->setBrush(pc);
		painter->setPen(QPen(pc.darker(150), 1.0));
		if (pin.type == PinType::Execution)
		{
			//执行流三角型流向节点
			QPolygonF tri;
			tri << QPointF(-2, y - 6) << QPointF(-2, y + 6) << QPointF(8, y);
			painter->drawPolygon(tri);
		}
		else 
		{
			//普通数据引脚圆点
			painter->drawEllipse(QPointF(0, y), 6, 6);
		}
		//输入标签
		painter->setPen(QColor("#E2E8F0"));
		painter->drawText(QRectF(12, y - 10, w / 2 - 16, 20),Qt::AlignVCenter | Qt::AlignLeft, pin.name);
	}
	// ---- 引脚：Output ----
	for (const auto& pin :_outputPins)
	{
		// 绘制输出引脚
		QColor pc = pinColorFor(pin.type);
		qreal y = pin.localY;
		painter->setBrush(pc);
		painter->setPen(QPen(pc.darker(150), 1.0));

		if (pin.type == PinType::Execution) {
			QPolygonF tri;
			tri << QPointF(w + 2, y - 6) << QPointF(w + 2, y + 6) << QPointF(w - 8, y);
			painter->drawPolygon(tri);
		}
		else {
			painter->drawEllipse(QPointF(w, y), 6, 6);
		}
		painter->setPen(QColor("#E2E8F0"));
		painter->drawText(QRectF(w / 2 + 12, y - 10, w / 2 - 16, 20),Qt::AlignVCenter | Qt::AlignRight, pin.name);
	}
	painter->restore();//恢复绘图状态
}

/*
* @brief 添加输入引脚
* @param name 引脚名
* @param type 引脚类型
* @return
*/
void BlueprintNode::addInputPin(const QString& name, PinType type)
{
	_inputPins.append({ _nextPinId++, name, PinDirection::Input, type, 0, 0 });
	updateSize();
	emit pinsChanged();
}
/*
* @brief 添加输出引脚
* @param name 引脚名
* @param type 引脚类型
* @return
*/
void BlueprintNode::addOutputPin(const QString& name, PinType type)
{
	_outputPins.append({ _nextPinId++, name, PinDirection::Output, type, 0, 0 });
	updateSize();
	emit pinsChanged();
}
/*
* @brief 清除引脚
* @param
* @return
*/
void BlueprintNode::clearPins()
{
	_inputPins.clear();
	_outputPins.clear();
	updateSize();
}
/*
* @brief 返回引脚数量
* @param
* @return 引脚数量
*/
int BlueprintNode::inputPinCount() const
{
	return _inputPins.size();
}
int BlueprintNode::outputPinCount() const
{
	return _outputPins.size();
}

/*
* @brief 引脚场景坐标
* @param
* @return 引脚场景坐标
*/
QPointF BlueprintNode::pinScenePos(bool isOutput, int index) const
{
	return isOutput ? getOutputPinScenePos(index) : getInputPinScenePos(index);
}
/*
* @brief 引脚信息
* @param isOutput 引脚输入输出类型
* @param index 引脚索引
* @param pinId 接受id
* @param pinName 接收引脚名
* @param pinType 接收引脚类型
* @return 
*/
bool BlueprintNode::pinInfo(bool isOutput, int index, int& pinId, QString& pinName, PinType& pinType) const
{
	const QList<Pin>& pins = isOutput ? _outputPins : _inputPins;
	if (index < 0 || index >= pins.size()) return false;
	pinId = pins[index].id;
	pinName = pins[index].name;
	pinType = pins[index].type;
	return true;
}
/*
* @brief 引脚颜色
* @param isOutput 引脚输入输出类型
* @param index 引脚索引
* @return 引脚颜色
*/
QColor BlueprintNode::pinColor(bool isOutput, int index) const
{
	const QList<Pin>& pins = isOutput ? _outputPins : _inputPins;
	if (index < 0 || index >= pins.size()) return QColor("#94A3B8");
	return pinColorFor(pins[index].type);
}
/*
* @brief 引脚id
* @param
* @return 引脚id
*/
int BlueprintNode::nodeId() const
{
	return this->_nodeId;
}
/*
* @brief 设置节点名称
* @param  name 节点名
* @return
*/
void BlueprintNode::setNodeName(const QString& name)
{
	_nodeName = name;
	update();
}
/*
* @brief 获取引脚在场景中的绝对坐标
* @param  name 节点名
* @return
*/
QPointF BlueprintNode::getInputPinScenePos(int index) const
{
	if (index < 0 || index >= _inputPins.size())
		return {};
	return mapToScene(QPointF(0.0, _inputPins[index].localY));
}
QPointF BlueprintNode::getOutputPinScenePos(int index) const
{
	if (index < 0 || index >= _outputPins.size())
		return {};
	return mapToScene(QPointF(kNodeWidth, _outputPins[index].localY));
}

/*
* @brief 命中检测，检测范围为引脚原点的 2 倍半径内接菱形
* @param  scenePos 鼠标点击位置
* @param  isOutput 输出引脚标志
* @param  pinIndex 引脚索引
* @return true 命中，false 未命中
*/
bool BlueprintNode::hitPin(const QPointF& scenePos, bool& isOutput, int& pinIndex) const
{
	QPointF local = mapFromScene(scenePos);
	qreal r = kPinHitRadius;
	for (int i = 0; i < _outputPins.size(); ++i)
	{
		QPoint center(kNodeWidth, _outputPins[i].localY);
		if ((local - center).manhattanLength() < r * 2)
		{
			//如果鼠标点击位置距离引脚中心小于引脚半径，判断为命中
			isOutput = true;
			pinIndex = i;
			return true;
		}
	}
	for (int i = 0; i < _inputPins.size(); ++i)
	{
		QPoint center(0, _inputPins[i].localY);
		if ((local - center).manhattanLength() < r * 2)
		{
			//如果鼠标点击位置距离引脚中心小于引脚半径，判断为命中
			isOutput = false;
			pinIndex = i;
			return true;
		}
	}
	return false;
}
/*
* @brief 根据节点引脚数重新计算高度
* @param 
* @return
*/
void BlueprintNode::updateSize()
{
	int rows = qMax(_inputPins.size(), _outputPins.size());
	if (rows == 0) rows = 1;
	_totalHeight = kTitleBarHeight + rows * kPinRowHeight + kBottomPadding;
	for (int i = 0; i < _inputPins.size(); ++i)
		_inputPins[i].localY = pinLocalY(i);
	for (int i = 0; i < _outputPins.size(); ++i)
		_outputPins[i].localY = pinLocalY(i);
	prepareGeometryChange();
	update();
}
/*
* @brief 引脚局部Y坐标计算
* @param row 引脚行号
* @return 局部Y坐标
*/
qreal BlueprintNode::pinLocalY(int row) const
{
	// 标题栏底 + 第 row 行居中（加个 4px 的小偏移让视觉更居中）
	return kTitleBarHeight + kPinRowHeight * (row + 0.5) + 4.0;
}
/*
* @brief 根据节点类型返回标题栏颜色
* @param t 节点类型
* @return 标题栏色相
*/
qreal BlueprintNode::titleColorFor(NodeType t) const
{
	// 返回一个 hue 值，paint 里用 QColor::fromHsv 生成渐变
	switch (t) {
	case NodeType::Event:     return 14.0;   // 红橙
	case NodeType::Function:  return 209.0;  // 蓝
	case NodeType::Variable:  return 138.0;  // 绿
	case NodeType::Operation: return 38.0;   // 琥珀
	case NodeType::Branch:    return 272.0;  // 紫
	case NodeType::Sequence:  return 189.0;  // 青
	case NodeType::Flowchart: return 210.0;  // 石板灰
	default:                  return 210.0;
	}
}
/*
* @brief 根据引脚点类型返回引脚颜色
* @param t 引脚类型
* @return 引脚颜色
*/
QColor BlueprintNode::pinColorFor(PinType t) const
{
	switch (t) {
	case PinType::Execution: return QColor("#FFFFFF");// 执行流用白色
	case PinType::Integer:   return QColor("#FACC15");
	case PinType::Float:     return QColor("#FB923C");
	case PinType::String:    return QColor("#22D3EE");
	case PinType::Boolean:   return QColor("#EF4444");
	case PinType::Object:    return QColor("#A78BFA");
	case PinType::Any:       return QColor("#94A3B8");
	}
	return QColor("#94A3B8");
}
/*
* @brief 鼠标按下事件：记录当前场景坐标，判断是否点到引脚
* @param event 鼠标事件
* @return
*/
void BlueprintNode::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
	if (event->button() == Qt::LeftButton)
	{
		bool isOut;
		int  pinIdx;
		if (hitPin(event->scenePos(), isOut, pinIdx))
		{
			//将节点标记为拉线状态，此时节点位置不会随着鼠标拖拽而移动
			_isDraggingPin = true;
			_draggingPinId = isOut ? _outputPins[pinIdx].id : _inputPins[pinIdx].id;
			_dragCurrentScenePos = event->scenePos();

			emit clicked(_nodeName, 
				isOut ? _outputPins[pinIdx].id : _inputPins[pinIdx].id, 
				isOut ? _outputPins[pinIdx].name : _inputPins[pinIdx].name,
				isOut ? _outputPins[pinIdx].type : _inputPins[pinIdx].type,
				event->scenePos());
			emit pinPressed(this, isOut, pinIdx, event->scenePos());
			event->accept();
			return;
		}
		emit clicked(_nodeName, _nodeType, event->scenePos());
	}
	QGraphicsObject::mousePressEvent(event);
}
/*
* @brief 鼠标双击事件，双击直接向上抛信号
* @param event 鼠标事件
* @return
*/
void BlueprintNode::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event)
{
	if (event->button() == Qt::LeftButton)
		emit doubleClicked();
	QGraphicsObject::mouseDoubleClickEvent(event);
}
/*
* @brief 鼠标移动事件，如果正在拖拽引脚，则更新拖拽状态并刷新场景，否则调用基类的拖拽节点事件
* @param event 鼠标事件
* @return
*/
void BlueprintNode::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
{
	if (_isDraggingPin) {
		_dragCurrentScenePos = event->scenePos();
		if (scene()) scene()->update();
		event->accept();
		return;
	}
	QGraphicsObject::mouseMoveEvent(event);
}
/*
* @brief 鼠标释放事件，状态回复到无拖拽节点，取消引脚的状态与记录，如果未选中引脚，则调用基类的拖拽节点事件
* @param event 鼠标事件
* @return
*/
void BlueprintNode::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
	if (_isDraggingPin) {
		_isDraggingPin = false;
		_draggingPinId = -1;
		if (scene()) scene()->update();
		event->accept();
		return;
	}
	QGraphicsObject::mouseReleaseEvent(event);
}
/*
* @brief 节点位置变化事件，节点移动时发出 nodeMoved 信号，并刷新场景
* @param event 鼠标事件
* @return
*/
QVariant BlueprintNode::itemChange(GraphicsItemChange change, const QVariant& value)
{
	if (change == ItemPositionHasChanged) {
		emit nodeMoved();
		if (scene()) scene()->update();
	}
	return QGraphicsObject::itemChange(change, value);
}