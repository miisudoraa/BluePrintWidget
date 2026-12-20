#pragma once

#include <QGraphicsObject>
#include <QGraphicsPathItem> //贝塞尔连接线
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QStyleOptionGraphicsItem>
#include <QStyle>
#include "BlueprintPin.h"

/*
设计内容：
1.类似虚幻5的蓝图功能，做一个可视化节点拖动
2.每个蓝图结点有自己的事件，单机双击拖动等事件
3.能够跟虚幻5的蓝图一样两个蓝图之间可以手动连线
4.能够跟虚幻5的蓝图一样，可以做成一个封装着函数的蓝图widget，左侧是输入右侧输出
5.上传git便于我在不同计算机随心所欲的开发维护
6.使用qt6.9.3，但是也要做qt5的向下兼容
*/
static int g_nodeIdSeq = 0;//自增id
class BlueprintNode  : public QGraphicsObject
{
	Q_OBJECT

public:
	BlueprintNode(NodeType nodeType = NodeType::Function,const QString& name = QStringLiteral("NewNode"),QGraphicsItem* parent = nullptr);
	~BlueprintNode();
	// ====== QGraphicsObject 接口 ======
	QRectF boundingRect() const override;
	void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget = nullptr) override;
	// ====== 引脚操作 ======
	//添加引脚
	void addInputPin(const QString& name, PinType type = PinType::Any);
	void addOutputPin(const QString& name, PinType type = PinType::Any);
	void clearPins();
	int inputPinCount() const;
	int outputPinCount() const;
	//引脚坐标
	QPointF pinScenePos(bool isOutput, int index) const;
	bool pinInfo(bool isOutput, int index, int& pinId, QString& pinName, PinType& pinType) const;
	QColor pinColor(bool isOutput, int index) const;
	int nodeId() const;
	// ====== 属性读写 ======
	NodeType nodeType() const { return _nodeType; }
	QString nodeName() const { return _nodeName; }
	void setNodeName(const QString& name);
	// 引脚在场景中的绝对坐标（连线用）
	QPointF getInputPinScenePos(int index)  const;
	QPointF getOutputPinScenePos(int index) const;
	// 命中检测：根据场景坐标判断是否点中引脚，返回 {isOutput, pinIndex}
	bool hitPin(const QPointF& scenePos, bool& isOutput, int& pinIndex) const;

signals:
	void clicked(const QString& nodeName, const NodeType& nodeType,const QPointF& scenePos);
	void clicked(const QString& nodeName, const int& pinId,const QString&pinName, const PinType& pinType,const QPointF& scenePos);
	void doubleClicked();
	void selected();
	void nodeMoved();
	void pinPressed(BlueprintNode* node, bool isOutput, int pinIndex, const QPointF& scenePos);
	void pinsChanged();
protected:
	// ====== 事件重写 ======
	void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
	void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) override;
	void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
	void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
	QVariant itemChange(GraphicsItemChange change, const QVariant& value) override;
private:
	void updateSize();                  //根据引脚数重算 m_totalHeight + 所有 Pin.localY
	qreal pinLocalY(int row) const;      // 第 row 行引脚中心的局部 Y
	qreal titleColorFor(NodeType t) const;//根据节点类型返回标题栏颜色
	QColor pinColorFor(PinType t) const;//根据引脚类型返回引脚颜色
private:
	// ====== 基础属性 ======
	int _nodeId;
	NodeType _nodeType;       // 节点类型
	QString _nodeName;       // 节点显示名称
	QColor _titleColor;     // 标题栏颜色（按类型定）
	QColor _bodyColor;      // 主体背景色

	// ====== 引脚数据 ======
	struct Pin {
		int id;
		QString name;
		PinDirection direction;
		PinType type;
		qreal localX;
		qreal localY;
		// 连接线的起点/终点（贝塞尔曲线控制点相关）
	};
	struct PinTypeStyle {
		PinType type;		//引脚类型
		QColor color;      // 引脚圆点颜色
		QString symbol;     // 前缀符号（如 % 表示整数）
	};
	// 映射关系示例：
	// Execution → 白色 (#FFFFFF)  // 执行流用三角
	// Integer   → 黄色 (#FFD700)
	// Float     → 橙色 (#FF8C00)
	// String    → 青色 (#00CED1)
	// Boolean   → 红色 (#FF4444)
	// Object    → 紫色 (#9370DB)
	QList<Pin> _inputPins;
	QList<Pin> _outputPins;

	// ====== 交互状态 ======
	bool _isDraggingPin;  // 是否正在拖拽引脚连线
	int _draggingPinId;  // 当前拖拽的引脚ID
	QPointF _dragCurrentScenePos; // 拖拽中鼠标当前场景坐标（给 Scene 画临时贝塞尔用）

	// ====== 布局参数（集中一处，后续调整改这里即可） ======
	static constexpr qreal kNodeWidth = 200.0;
	static constexpr qreal kTitleBarHeight = 28.0;
	static constexpr qreal kPinRowHeight = 24.0;
	static constexpr qreal kPinHitRadius = 10.0;
	static constexpr qreal kBottomPadding = 12.0;
	static constexpr qreal kCornerRadius = 6.0;
	qreal _totalHeight;       // 节点总高度（由 updateSize 算）
	int _nextPinId = 0;     // 分配 Pin.id
};
