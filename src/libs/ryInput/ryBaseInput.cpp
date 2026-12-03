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

void ryBaseInput::push(const Image aImage)
{
    FNENTER();
    FNARG(aImage.toQString(), QString);
    mImageList.push_back(aImage);
    FNRTNVOID();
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
    FNRTNVOID();
}

Image ryBaseInput::take()
{
    FNENTER();
    Image result;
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
    FNRTNVALUE(result.id().toString(), QString);
    return result;
}


