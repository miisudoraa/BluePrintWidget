#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_BluePrintWidget.h"
#include "BluePrintEditorWidget.h"

class BluePrintWidget : public QMainWindow
{
    Q_OBJECT

public:
    BluePrintWidget(QWidget *parent = nullptr);
    ~BluePrintWidget();

private:
    Ui::BluePrintWidgetClass ui;
	BluePrintEditorWidget* testUnit;	//蓝图编辑器窗口
};
