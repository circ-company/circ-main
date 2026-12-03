#include "RYApplication.h"

#include <QAction>
#include <QTimer>

#include <Log.h>

#include <RYMainWindow.h>
#include <ryBaseInput.h>
#include <ryFilesInput.h>

RYApplication::RYApplication(int argc, char * argv[])
    : Application(argc, argv)
{
    FNENTER();
    setObjectName("RYApplication");
    QTimer::singleShot(100, this, &RYApplication::initialize);
}

void RYApplication::initialize()
{
    FNENTER();
//    DUMPVAR(arguments().join('^'));
    Application::initialize();
    QString tInputArg;
    if (argCount() < 1)
        tInputArg = argAt(0);
    if (tInputArg.isEmpty())
        tInputArg = "./Input";
    mInputDir = QDir::current();
    DUMPVAR(mInputDir.absolutePath());
    DUMPVAR(tInputArg);
    DUMPVAR(mInputDir.exists(tInputArg));
    if (mInputDir.exists(tInputArg))
        mInputDir.cd(tInputArg);
    DUMPVAR(mInputDir.absolutePath());

    ryFilesInput * pFilesInput = new ryFilesInput(mInputDir, this);
    NEWOBJ(pFilesInput, ryFilesInput, this);
    mpFilesInput = qobject_cast<ryFilesInput *>(pFilesInput);
    MASSERT(mpFilesInput);
    mpFilesInput->initialize();
    mpFilesTimer = new QTimer(this);
    MASSERT(mpFilesTimer);
    QTimer::singleShot(100, this, &RYApplication::setup);
    FNEMIT("initialized");
    emit initialized();
    FNRTNVOID();
}

void RYApplication::setup()
{
    FNENTER();
    Application::setup();
    ASSERT(mpFilesInput);
    mpFilesInput->setup();
    ASSERT(mpFilesTimer);
    mpFilesTimer->setInterval(mSampleMsec);
    Q_ASSERT(connect(mpFilesTimer, &QTimer::timeout,
            this, &RYApplication::processFile));
    Q_ASSERT(connect(this, &RYApplication::taken,
                     mainWin(), &RYMainWindow::took));
    QTimer::singleShot(100, this, &RYApplication::start);
    FNEMIT(setuped);
    emit setuped();
    FNRTNVOID();
}

void RYApplication::start()
{
    FNENTER();
    Application::start();
    ASSERT(mpFilesInput);
    mpFilesInput->start();
    ASSERT(mpFilesTimer);
    FNEMIT(started);
    emit started();
    FNRTNVOID();
}

void RYApplication::processFile()
{
    FNENTER();
    Application::processFile();
    ASSERT(mpFilesInput);
    WANTDO("mpFilesInput->pop() & popped() signal handler");
<<<<<<< HEAD
<<<<<<< HEAD
    Image tImage = mpFilesInput->take();
    if (tImage.notNull())
=======
    QImage tQImage = mpFilesInput->take();
    if ( ! tQImage.isNull())
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
    Image tImage = mpFilesInput->take();
    if (tImage.notNull())
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
    {
        FNEMIT(taken);
        emit taken(tImage);
    }
    else
    {
        FNEMIT(finished);
        emit finished();
    }
    FNRTNVOID();
}

void RYApplication::finish()
{
    FNENTER();

    FNEMIT(finished);
    emit finished();
    FNRTNVOID();
}

