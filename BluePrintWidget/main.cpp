#include "mainWindow.h"
#include <QtWidgets/QApplication>

#define TESTENABLE
#ifdef TESTENABLE
#include"testforFuncConnection.h"
#endif

int main(int argc, char *argv[])
{
    
#ifdef TESTENABLE
    test();
    return 0;
#elif
    QApplication app(argc, argv);
    BluePrintWidget window;
    window.show();
    return app.exec();
#endif // TESTENABLE
    
}
