#include "ryFilesInput.h"

#include <QDir>

#include <Log.h>

ryFilesInput::ryFilesInput(const QDir &aDir, QObject *parent)
    : ryBaseInput(aDir, parent)
{
    setObjectName("ryFilesInput:" + dir().path());
}

void ryFilesInput::initialize()
{
    FNENTER();
    FNEMIT("initialized");
    emit initialized();
    FNRTNVOID();

}

void ryFilesInput::setup()
{
    FNENTER();
    FNEMIT("setuped");
    emit setuped();
    FNRTNVOID();

}

void ryFilesInput::start()
{
    FNENTER();
    DUMPVAR(dir().absolutePath());
    QDir tDir = dir();
    EXPECTIS(tDir.exists());
    EXPECTIS(tDir.isReadable());
    DUMPVAR(tDir.absolutePath());
    QStringList tFileNameFilters;
    tFileNameFilters = QStringList() << "*.jpg" << "*.JPG"
                                     << "*.png" << "*.PNG";
    mFIList.set(tDir.entryInfoList(tFileNameFilters));
    DUMPVAR(mFIList.count());
    if (mFIList.isEmpty())
    {
        FNEMIT(finished);
        emit finished();
        return;                                             /*/===\*/
    }

    foreach(const FileInfo cFI, mFIList)
    {
        DUMPVAR(cFI);
        QImage tImage(cFI.filePath());
        if ( ! tImage.isNull())
            push(tImage);
    }
    FNEMIT(started);
    emit started();
}


