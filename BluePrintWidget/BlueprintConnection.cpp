#include "BlueprintConnection.h"
#include "BlueprintNode.h"
#include <QtMath>

BlueprintConnection::BlueprintConnection(QGraphicsPathItem* parent)
	: QGraphicsPathItem(parent)
{
	
}

BlueprintConnection::~BlueprintConnection()
{}
/*
* @brief 连线开始
* @param node 起始节点
* @param isOutput 引脚是否是输出引脚
* @param index 引脚索引
* @param color 颜色
* @return
*/
void BlueprintConnection::startPending(BlueprintNode* node, bool isOutput, int pinIndex, const QColor & color)
{
	if (!node || pinIndex < 0)
		return;
	_pending = true;
	_srcNode = node;
	_srcIsOutput = isOutput;
	_color = color.isValid() ? color : QColor(148, 163, 184);
	_startPos = node->pinScenePos(isOutput, pinIndex);
	_endPos = _startPos;
	applyPen(true);
	// 自由端按"反向引脚"处理，形态才是先离开再弯向目标
	setPath(buildPath(_startPos, _srcIsOutput, _endPos, !_srcIsOutput));
}

/*
* @brief 绘制终点实时更新
* @param scenePos 自由端在场景位置
* @return
*/
void BlueprintConnection::updatePendingEnd(const QPointF& scenePos)
{
	if (_pending)
		_endPos = scenePos;
	setPath(buildPath(_startPos, _srcIsOutput, _endPos, !_srcIsOutput));
}

void BlueprintConnection::setEndpoints(BlueprintNode* a, bool aIsOutput, int aIndex, BlueprintNode* b, bool bIsOutput, int bIndex)
{
	if (!a || !b) return;
	BlueprintNode* outNode = aIsOutput ? a : b;
	BlueprintNode* inNode = aIsOutput ? b : a;
	const int outIdx = aIsOutput ? aIndex : bIndex;
	const int inIdx = aIsOutput ? bIndex : aIndex;
	Q_UNUSED(bIsOutput);
	_srcNode = outNode;  
	_srcIsOutput = true;  
	_srcIndex = outIdx;

	_dstNode = inNode;   
	_dstIsOutput = false; 
	_dstIndex = inIdx;
	_pending = false;
	refresh();
}

bool BlueprintConnection::isPending() const
{
	return _pending;
}

void BlueprintConnection::refresh()
{
	if (_pending) return;
	if (!_srcNode || !_dstNode) 
	{ 
		setVisible(false); 
		return; 
	}
	setVisible(true);
	_startPos = _srcNode->pinScenePos(_srcIsOutput, _srcIndex);
	_endPos = _dstNode->pinScenePos(_dstIsOutput, _dstIndex);

	applyPen(false);//绘制完成
	setPath(buildPath(_startPos, _srcIsOutput, _endPos, _dstIsOutput));
}

void BlueprintConnection::setColor(const QColor& color)
{
	_color = color.isValid() ? color : _color;
	if (!_pending) 
		refresh();
}

bool BlueprintConnection::connectsPin(const BlueprintNode* node, bool isOutput, int pinIndex) const
{
	return (_srcNode == node && _srcIsOutput == isOutput && _srcIndex == pinIndex)
		|| (_dstNode == node && _dstIsOutput == isOutput && _dstIndex == pinIndex);
}

PinRef BlueprintConnection::sourceRef() const
{
	return PinRef{ _srcNode.data(), _srcIsOutput, _srcIndex };
}

PinRef BlueprintConnection::targetRef() const
{
	return PinRef{ _dstNode.data(), _dstIsOutput, _dstIndex };
}

/*
* @brief 设置曲线拖拽中/成形后的样式
* @param preview true 预绘制 false 绘制完成
* @return
*/
void BlueprintConnection::applyPen(bool preview)
{
	QPen pen(preview ? _color.lighter(120) : _color, preview ? 2.0 : 3.0, preview ? Qt::DashLine : Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
	setPen(pen);
}

QPainterPath BlueprintConnection::buildPath(const QPointF& start, bool startIsOutput, const QPointF& end, bool endIsOutput)
{
	qreal dx = end.x() - start.x();
	//外推距离 横向越远越平缓
	const qreal offset = qMax(60.0, qAbs(dx) * 0.5);
	const QPointF c1(start.x() + (startIsOutput ? offset : -offset), start.y());//贝塞尔控制点1
	const QPointF c2(end.x() + (endIsOutput ? offset : -offset), end.y());//贝塞尔控制点2
	QPainterPath path(start);
	path.cubicTo(c1, c2, end);//三点控制
	return QPainterPath();
}
