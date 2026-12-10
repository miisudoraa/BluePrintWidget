#include "BluePrintWidget.h"
#include <QDebug>

BluePrintWidget::BluePrintWidget(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    // 创建蓝图单元，放入 MainWindow 的中央控件
    testUnit = new BasicBluePrintUnit(centralWidget());

    // 设置位置
    testUnit->move(100, 100);

    // 显示
    testUnit->show();

    resize(800, 600);
}





BluePrintWidget::~BluePrintWidget()
{}

