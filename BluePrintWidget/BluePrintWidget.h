#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_BluePrintWidget.h"
#include "BasicBluePrintUnit.h"

class BluePrintWidget : public QMainWindow
{
    Q_OBJECT

public:
    BluePrintWidget(QWidget *parent = nullptr);
    ~BluePrintWidget();

private:
    Ui::BluePrintWidgetClass ui;
    BasicBluePrintUnit* testUnit;
};

