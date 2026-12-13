#include "mainWindow.h"
#include <QDebug>
#include <QVBoxLayout>

BluePrintWidget::BluePrintWidget(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    // 创建蓝图单元，放入 MainWindow 的中央控件
	testUnit = new BluePrintEditorWidget(ui.centralWidget);
	QVBoxLayout* layout = new QVBoxLayout(ui.centralWidget);
	layout->setContentsMargins(0, 0, 0, 0);
	layout->addWidget(testUnit);
}

BluePrintWidget::~BluePrintWidget()
{}
