#include "RYApplication.h"
#include "RYMainWindow.h"

int main(int argc, char *argv[])
{
    RYApplication a(argc, argv);
    RYMainWindow w(&a);
    a.mainWin(&w);
    return a.exec();
}
