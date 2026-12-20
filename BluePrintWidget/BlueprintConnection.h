#pragma once

#include <QObject>
#include <QGraphicsPathItem>
#include <QPainterPath>
#include <QPointF>
#include <QPointer>
#include <QPen>
#include <QColor>
class BlueprintNode;
//贝塞尔曲线起始点
struct BezierControlPoints
{
	QPointF cp1;
	QPointF cp2;
};
//引出节点携带的数据(先占位，传递数据的逻辑先不写，因为要判断前点的类型，先考虑泛型思路，等拉线逻辑完善后再做)
struct FormerNodePinData
{
	int nodeId;
	int pinIndex;
	bool isOutput;
};
//引脚引用
struct PinRef
{
	BlueprintNode* node = nullptr;
	bool isOutput = false;
	int  index = -1;
	bool isValid() const { return node != nullptr && index >= 0; }
};
class BlueprintConnection  : public QGraphicsPathItem
{

public:
	BlueprintConnection(QGraphicsPathItem* parent = nullptr);
	~BlueprintConnection();
	//连线开始
	void startPending(BlueprintNode* node ,bool isOutput,int index, const QColor& color);
	//绘制终点实时更新
	void updatePendingEnd(const QPointF& scenePos);
	//连线结束
	void setEndpoints(BlueprintNode* a, bool aIsOutput, int aIndex,BlueprintNode* b, bool bIsOutput, int bIndex);
	bool isPending() const;
	void refresh();                 // 节点移动 / 引脚重排后重算
	void setColor(const QColor& color);
	// ====== 查询 ======
	bool connectsPin(const BlueprintNode* node, bool isOutput, int pinIndex) const;
	PinRef sourceRef() const;
	PinRef targetRef() const;
protected:
	//void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;
private:
	void applyPen(bool preview);//设置曲线拖拽中/成形后的样式
	// 三次贝塞尔路径：控制点沿引脚"朝外方向"外推
	static QPainterPath buildPath(const QPointF& start, bool startIsOutput,const QPointF& end, bool endIsOutput);
private:
	QPointer<BlueprintNode> _srcNode;   // 出发节点智能指针
	QPointer<BlueprintNode> _dstNode;	// 目标节点
	//判断
	bool _srcIsOutput = false;
	bool _dstIsOutput = false;
	int _srcIndex = -1;
	int _dstIndex = -1;

	QPointF _startPos;
	QPointF _endPos;
	bool    _pending = false;
	QColor  _color = QColor(148, 163, 184);
};
