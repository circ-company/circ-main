#include "Image.h"

#include <QByteArray>
#include <QDataStream>
#include <QImage>

#include <Log.h>

Image::QIFormat Image::smQIFormatColor = QImage::Format_Invalid;
Image::QIFormat Image::smQIFormatGrey  = QImage::Format_Invalid;
Qt::AspectRatioMode Image::smMode = Qt::IgnoreAspectRatio;
<<<<<<< HEAD
<<<<<<< HEAD
QStringList Image::smFormatNames;
=======
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
QStringList Image::smFormatNames;
>>>>>>> 4e13dff (Refactor FaceWidget & others.)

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

<<<<<<< HEAD
<<<<<<< HEAD
=======
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
QString Image::toQString() const
{
    QString result;
    result = QString("Image: size(%1) format(%2) Id(%3)")
            .arg(size()).arg(format()).arg(id().toString());
    return result;
}

Image::QIFormat Image::format() const
{
    QIFormat result = QImage::Format_Invalid;
    if ( ! mQImage.isNull())
        result = mQImage.format();
    return result;
}

<<<<<<< HEAD
=======
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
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
        QImage tQImage(aFI.filePath());
        if ( ! tQImage.isNull())
        {
            tQImage.convertTo(baseColorFormat());
            if ( ! tQImage.isNull())
            {
                mFileInfo = aFI;
                mId.name(mFileInfo.absoluteFilePath());
                mId.key(mFileInfo.filePath());
                mQImage = tQImage;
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
<<<<<<< HEAD
<<<<<<< HEAD
        tImage = aQImage.convertedTo(baseGreyFormat());
    else
        tImage = aQImage.convertedTo(baseColorFormat());
=======
        QImage tImage = aQImage.convertedTo(baseGreyFormat());
    else
        QImage tImage = aQImage.convertedTo(baseColorFormat());
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
        tImage = aQImage.convertedTo(baseGreyFormat());
    else
        tImage = aQImage.convertedTo(baseColorFormat());
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
    WASSERT(!"done?");
    if ( ! tImage.isNull())
    {
        mQImage = tImage;
<<<<<<< HEAD
<<<<<<< HEAD
        result.set(true);
    }
    return bool(result);
}

Pixmap Image::pixmap()
{
    Pixmap result;
    if (notNull())
        result = Pixmap(toQImage());
=======
        result.set();
    }
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
        result.set(true);
    }
    return bool(result);
}

Pixmap Image::pixmap()
{
    Pixmap result;
    if (notNull())
        result = Pixmap(toQImage());
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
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

Count Image::formatCount()
{
    return  QImage::NImageFormats;
}

QStringList Image::dirEntryFilters()
{
    // TODO ImageIOFormats class, etc.
    QStringList result;
    result << "*.jpg" << "*.JPG";
    result << "*.png" << "*.PNG";
    return result;
}

<<<<<<< HEAD
<<<<<<< HEAD
=======
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
QStringList Image::formatNameList()
{
    QStringList result;
    const QStringList cNames = formatNames();
    for (Index qif=QImage::Format_Invalid;
         qif < Index(formatCount());
         ++qif)
        result << QString("%1=%2").arg(qif, 2).arg(cNames[qif]);
    return result;
}

QStringList Image::formatNames()
{
    QStringList result;
    if (smFormatNames.isEmpty())
    {
        smFormatNames.append("Invalid");
        smFormatNames.append("Mono");
        smFormatNames.append("MonoLSB");
        smFormatNames.append("Indexed8");
        smFormatNames.append("RGB32");
        smFormatNames.append("ARGB32");
        smFormatNames.append("ARGB32_Premultiplied");
        smFormatNames.append("RGB16");
        smFormatNames.append("ARGB8565_Premultiplied");
        smFormatNames.append("RGB666");
        smFormatNames.append("ARGB6666_Premultiplied");
        smFormatNames.append("RGB555");
        smFormatNames.append("ARGB8555_Premultiplied");
        smFormatNames.append("RGB888");
        smFormatNames.append("RGB444");
        smFormatNames.append("ARGB4444_Premultiplied");
        smFormatNames.append("RGBX8888");
        smFormatNames.append("RGBA8888");
        smFormatNames.append("RGBA8888_Premultiplied");
        smFormatNames.append("BGR30");
        smFormatNames.append("A2BGR30_Premultiplied");
        smFormatNames.append("RGB30");
        smFormatNames.append("A2RGB30_Premultiplied");
        smFormatNames.append("Alpha8");
        smFormatNames.append("Grayscale8");
        smFormatNames.append("RGBX64");
        smFormatNames.append("RGBA64");
        smFormatNames.append("RGBA64_Premultiplied");
        smFormatNames.append("Grayscale16");
        smFormatNames.append("BGR888");
        smFormatNames.append("RGBX16FPx4");
        smFormatNames.append("RGBA16FPx4");
        smFormatNames.append("RGBA16FPx4_Premultiplied");
        smFormatNames.append("RGBX32FPx4");
        smFormatNames.append("RGBA32FPx4");
        smFormatNames.append("RGBA32FPx4_Premultiplied");
        smFormatNames.append("CMYK8888");
    }
    result = smFormatNames;
    return result;
}

QString Image::formatName(const QIFormat aQIF)
{
    return (aQIF >= 0 && aQIF < formatCount())
            ? formatNames().at(aQIF)
            : QString();
}

Image::QIFormat Image::baseColorFormat()
{
    return smQIFormatColor ? smQIFormatColor : QImage::Format_ARGB32;
}

=======
Image::QIFormat Image::baseColorFormat()
{
    return smQIFormatColor ? smQIFormatColor : QImage::Format_ARGB32;
}

>>>>>>> cd11ad7 (Refactor Image & Id.)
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
