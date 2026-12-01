#include "Image.h"

#include <QByteArray>
#include <QDataStream>

#include <Log.h>

Image::QIFormat Image::smQIFormatColor = QImage::Format_Invalid;
Image::QIFormat Image::smQIFormatGrey  = QImage::Format_Invalid;
Qt::AspectRatioMode Image::smMode = Qt::IgnoreAspectRatio;

Image::Image(const QFileInfo &aFI)
{
    qRegisterMetaType(QMetaType::fromName("Image"));
    set(aFI);
}

Image::Image(const QImage &aQImage, const Id &aId)
{
    qRegisterMetaType(QMetaType::fromName("Image"));
    set(aQImage), set(aId);
}

QVariant Image::toVariant() const
{
    QVariant result;
    QByteArray tBytes;
    QDataStream tDS(tBytes);
    tDS << id().toVariant() << mFileInfo.toVariant()
        << mUrl << mQImage;
    result.setValue(tBytes);
    return result;
}

void Image::clear()
{
    mId.clear();
    mQImage = QImage();
}

bool Image::set(const FileInfo &aFI)
{
    bool result = false;
    if ( ! aFI.isNull() && aFI.exists() && aFI.isReadable())
    {
        QImage tImage(aFI.filePath());
        if ( ! tImage.isNull())
        {
            tImage.convertTo(baseColorFormat());
            if ( ! tImage.isNull())
            {
                mFileInfo = aFI;
                mId.name(mFileInfo.absoluteFilePath());
                mId.key(mFileInfo.filePath());
                mQImage = tImage;
                result = true;
            }
        }
    }
    return result;
}

bool Image::set(const QImage &aQImage)
{
    FNENTER();
    TriBool result;
    QImage tImage;
    if (aQImage.isGrayscale())
        QImage tImage = aQImage.convertedTo(baseGreyFormat());
    else
        QImage tImage = aQImage.convertedTo(baseColorFormat());
    WASSERT(!"done?");
    if ( ! tImage.isNull())
    {
        mQImage = tImage;
        result.set();
    }
    return result;
}

// ---------------------- static -----------------------


QString Image::openFileFilters()
{
    // TODO ImageIOFormats class, etc.
    QString result;
    result = "JPEG Images (*.jpg);;PNG Images (*.png);;Images (*.jpg *.png)";
    return result;
}

QStringList Image::dirEntryFilters()
{
    // TODO ImageIOFormats class, etc.
    QStringList result;
    result << "*.jpg" << "*.JPG";
    result << "*.png" << "*.PNG";
    return result;
}

Image::QIFormat Image::baseColorFormat()
{
    return smQIFormatColor ? smQIFormatColor : QImage::Format_ARGB32;
}

QImage::Format Image::baseGreyFormat()
{
    return smQIFormatGrey ? smQIFormatGrey : QImage::Format_Grayscale8;
}

void Image::setColorFormat(const QIFormat aQIF)
{
    if (aQIF != QImage::Format_Invalid)
        smQIFormatColor = aQIF;
}

void Image::setGreyFormat(const QIFormat aQIF)
{
    if (aQIF != QImage::Format_Invalid)
        smQIFormatGrey = aQIF;
}
