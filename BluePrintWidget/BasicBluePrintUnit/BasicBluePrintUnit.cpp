#include "BasicBluePrintUnit.h"

#include <QLabel>
#include <QDebug>

BasicBluePrintUnit::BasicBluePrintUnit(QWidget *parent)
	: QWidget(parent)
{
    // 固定正方形大小
    //setFixedSize(200, 200);
    setGeometry(QRect(420, 200, 120, 80));
    setAttribute(Qt::WA_StyledBackground, true);
    setObjectName("BasicBluePrintUnit");
    QLabel* titleLabel = new QLabel("Hello", this);
    // 设置样式
    setStyleSheet(
        "#BasicBluePrintUnit {"
        "    background-color: #252526;"
        "    border: 2px solid #ff4444;"
        "    border-radius: 8px;"
        "}"
        "QLabel {"
        "    color: white;"
        "    background-color: transparent;"
        "    border: none;"
        "}"
    );
}


BasicBluePrintUnit::~BasicBluePrintUnit()
{}


