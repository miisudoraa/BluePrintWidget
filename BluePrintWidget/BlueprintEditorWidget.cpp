#include "BluePrintEditorWidget.h"
#include <QVBoxLayout>
#include <QWheelEvent>
BluePrintEditorWidget::BluePrintEditorWidget(QWidget *parent)
	: QWidget(parent), _scene(new BlueprintScene(this)), _splitter(new QSplitter(Qt::Horizontal, this))
{
	// 设置分割器为水平布局
	_view = new QGraphicsView(_scene, _splitter);
	_view->centerOn(0, 0);                      // 居中到原点
	_view->setRenderHint(QPainter::Antialiasing); // 抗锯齿
	_view->setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);//设置脏区域重绘
	_view->setCacheMode(QGraphicsView::CacheBackground); // 背景网格缓存成位图，拖节点时不重画网格
	_view->setOptimizationFlag(QGraphicsView::DontSavePainterState, true);
	_view->setFrameShape(QFrame::NoFrame);
	_splitter->addWidget(_view);
	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->setContentsMargins(0, 0, 0, 0);
	layout->addWidget(_splitter);
	// view安装事件过滤器
	_view->viewport()->installEventFilter(this);
}

BluePrintEditorWidget::~BluePrintEditorWidget()
{}

/*
* @brief 鼠标滚轮事件
* @param watched 监听对象
* @param event 事件
* @return true 已经消费不再传递 false 交回默认处理
*/
bool BluePrintEditorWidget::eventFilter(QObject * watched, QEvent * event)
{
	if (watched == _view->viewport() && event->type() == QEvent::Wheel)
	{
		//判断为滚轮事件
		auto* we = static_cast<QWheelEvent*>(event);
		if (we->modifiers() & Qt::ShiftModifier)
		{
			// Windows 会把 Shift+垂直滚轮转成水平滚轮，此时只有 x 分量有值，必须兜底
			const QPoint ad = we->angleDelta();
			const int delta = ad.y() != 0 ? ad.y() : ad.x();
			zoomAtCursor(delta);
			return true;   // 吃掉事件，避免同时发生滚动
		}
		return false;
	}
	return QWidget::eventFilter(watched, event);
}
/*
* @brief 以鼠标位置为锚点缩放
* @param delta 滚轮增量（正=放大 负=缩小）
* @return
*/
void BluePrintEditorWidget::zoomAtCursor(int delta)
{
	if (delta == 0) return;
	const qreal step = delta > 0 ? kZoomStep : 1.0 / kZoomStep;//滚轮缩放量
	const qreal target = qBound(kMinScale, _scale * step, kMaxScale);//设置缩放范围
	if (qFuzzyCompare(target, _scale)) return;   // 已撞到上下限

	// AnchorUnderMouse：Qt 内部以鼠标位置为锚点自动补偿平移，不用自己算 mapToScene
	const QGraphicsView::ViewportAnchor old = _view->transformationAnchor();
	_view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
	_view->scale(target / _scale, target / _scale);
	_view->setTransformationAnchor(old);
	_scale = target;
}
