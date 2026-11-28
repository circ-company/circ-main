#pragma once

#include <QObject>

#include <Size.h>
#include <Types.h>
#include <Url.h>

class ryBaseInput : public QObject
{
    Q_OBJECT
public: // types

protected: // ctors
public:
    ryBaseInput(const QDir &aDir, QObject *parent=nullptr);
    ryBaseInput * newUrl(const Url &aUrl, QObject * parent=nullptr);

public slots:
    virtual void initialize() {;}
    virtual void setup() {;}
    virtual void start() {;}
    virtual void push(const QImage aImage);
    virtual void pop();

signals:
    void initialized();
    void setuped();
    void started();
    void pushed(const QImage aImage, const Count aQueueCount);
    void popped(const QImage aImage, const Count aQueueCount);
    void taken(const QImage aImage, const Count aQueueCount);
    void finished();

public: // const
    Size scaleTo() const;
    QImage::Format colorFormat() const;

public: // non-const
    virtual QImage take();
    void scaleTo(const Size sz);


public: // pointer
    const QDir dir() const;


private:
    const QDir cmDir;
    Size mScaleSize=Size(128);
    QList<QImage> mImageList;
};

inline Size ryBaseInput::scaleTo() const { return mScaleSize; }
inline QImage::Format ryBaseInput::colorFormat() const { return QImage::Format_ARGB32; }
inline void ryBaseInput::scaleTo(const Size sz) { mScaleSize = sz; }
inline const QDir ryBaseInput::dir() const { return cmDir; }


