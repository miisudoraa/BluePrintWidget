#pragma once

#include <QObject>

class BlueprintConnection  : public QObject
{
	Q_OBJECT

public:
	BlueprintConnection(QObject *parent);
	~BlueprintConnection();
};
