#include "ryBaseInput.h"

#include <Log.h>
#include <ObjectHelper.h>

#include "ryFilesInput.h"

ryBaseInput::ryBaseInput(const QDir &aDir, QObject *parent)
    : QObject{parent}
    , cmDir(aDir)
{
    setObjectName("ryBaseInput:" + dir().path());
}

void ryBaseInput::push(const QImage aImage)
{
    FNENTER();
    FNARG(aImage.size(), "QSize");
    FNARG(aImage.format(), "QImageFormat");
    mImageList.push_back(aImage.scaled(scaleTo())
                         .convertedTo(colorFormat()));
}

void ryBaseInput::pop()
{
    FNENTER();
    if ( ! mImageList.isEmpty())
    {
        QImage tImage = mImageList.takeFirst();
        FNEMIT(popped);
        emit popped(tImage, mImageList.count());
    }
    if (mImageList.isEmpty())
    {
        FNEMIT(finished);
        emit finished();
    }
}

QImage ryBaseInput::take()
{
    FNENTER();
    QImage result;
    if ( ! mImageList.isEmpty())
    {
        result = mImageList.takeFirst();
        FNEMIT(taken);
        emit taken(result, mImageList.count());
    }
    if (mImageList.isEmpty())
    {
        FNEMIT(finished);
        emit finished();
    }
    return result;
}


