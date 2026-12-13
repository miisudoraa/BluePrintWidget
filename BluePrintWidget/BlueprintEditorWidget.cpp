#include "BluePrintEditorWidget.h"
#include <QVBoxLayout>
BluePrintEditorWidget::BluePrintEditorWidget(QWidget *parent)
	: QWidget(parent), _scene(new BlueprintScene(this)), _splitter(new QSplitter(Qt::Horizontal, this))
{
	// 设置分割器为水平布局
	_view = new QGraphicsView(_scene, _splitter);
	_view->centerOn(0, 0);                      // 居中到原点
	_view->setRenderHint(QPainter::Antialiasing); // 抗锯齿
	_view->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
	_splitter->addWidget(_view);
	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->setContentsMargins(0, 0, 0, 0);
	layout->addWidget(_splitter);
}

BluePrintEditorWidget::~BluePrintEditorWidget()
{}
