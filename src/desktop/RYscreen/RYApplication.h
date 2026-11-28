#pragma once

#include <Application.h>
//#include "../../libs/irqWidgets/Application.h"

#include <QDir>
#include <QFileInfo>
#include <QFileInfoList>
#include <QList>
#include <QJsonDocument>
#include <QStringList>
class QAction;
class QTimer;

#include <Types.h>
#include <Url.h>

#include <ryFilesInput.h>

class RYMainWindow;

//#include "ryTaskBar.h"

class RYApplication : public Application
{
    Q_OBJECT
public:
    RYApplication(int argc, char *argv[]);

public slots:
//    void run();
    void initialize();
    void setup();
    //void ready();
    void start();
    void processFile();
    void finish();

signals:
    void taken(const QImage aImage);
    void finished();

public: // const

public: // non-const

public: // pointers
    void mainWin(RYMainWindow * pMW);
    RYMainWindow * mainWin() const;


private:
    Milliseconds mSampleMsec=1000;

    QDir mInputDir;
    RYMainWindow * mpMainWin=nullptr;
    ryFilesInput * mpFilesInput=nullptr;
    QTimer * mpFilesTimer=nullptr;
};

inline void RYApplication::mainWin(RYMainWindow *pMW) { Q_CHECK_PTR(pMW); mpMainWin = pMW; }
inline RYMainWindow *RYApplication::mainWin() const { Q_CHECK_PTR(mpMainWin); return mpMainWin; }
