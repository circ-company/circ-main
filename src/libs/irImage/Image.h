#pragma once

#include <QMetaType>
#include <QImage>
#include <QVariant>

#include <Color.h>
#include <FileInfo.h>
#include <Id.h>
#include <SCRect.h>
#include <Size.h>

#include "Pixmap.h"

class Image
{
public: // types
    typedef QImage::Format QIFormat;

public: // ctors
    Image(const QFileInfo &aFI);
    Image(const Url &aUrl);
    Image(const QImage &aQImage, const Id &aId=Id());

public: // const
    bool isNull() const;
    Size size() const;
    SCRect rect() const;
    FileInfo fileInfo() const;
    Key fileKey() const;
    QImage toQImage() const;
    QVariant toVariant() const;

public: // non-const
    void clear();
    bool set(const FileInfo &aFI);
    bool set(const Url &aUrl);
    bool set(const QImage &aQImage);
    void set(const Id &aId);
    void set(const Color &aBackColor);
    void set(const Qt::AspectRatioMode &aMode);
    Pixmap pixmap();

public: // static
    static Size defaultSize();
    static QIFormat baseColorFormat();
    static QImage::Format baseGreyFormat();
    static void setColorFormat(const QIFormat aQIF);
    static void setGreyFormat(const QIFormat aQIF);
    static QString openFileFilters();
    static QStringList dirEntryFilters();
protected: // static
    static Size defaultSize(const Size aSize);

public: // pointers
    Id & id();
    Id id() const;
    QImage operator () () const;
    operator QImage () const;

public: // debug

private:
    Id mId;
    QImage mQImage;
    Pixmap mPixmap;
    Color mBackColor=Qt::blue;
    Milliseconds mCreatedEMS=0;
    FileInfo mFileInfo;
    Url mUrl;
    static Size smDefaultSize;
    static QIFormat smQIFormatColor;
    static QIFormat smQIFormatGrey;
    static Qt::AspectRatioMode smMode;

public: // QMetaType
    Image() = default;
    ~Image() = default;
    Image(const Image &) = default;
    Image &operator=(const Image &) = default;
    Image & it() { return *this; }
    const Image & it() const { return *this; }
};

Q_DECLARE_METATYPE(Image);

inline bool Image::isNull() const { return mQImage.isNull() || fileInfo().isNull(); }
inline Size Image::size() const { return toQImage().size(); }
inline QImage Image::toQImage() const { return mQImage; }
inline void Image::set(const Id &aId) { mId = aId; }
inline FileInfo Image::fileInfo() const { return mFileInfo; }
inline Key Image::fileKey() const { return mId.key(); }
inline Id Image::id() const { return mId; }
inline Image::operator QImage() const { return toQImage(); }
inline QImage Image::operator ()() const { return toQImage(); }

