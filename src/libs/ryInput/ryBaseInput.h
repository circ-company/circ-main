#pragma once

#include <QObject>

#include <Image.h>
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
    virtual void push(const Image aImage);
    virtual void pop();

signals:
    void initialized();
    void setuped();
    void started();
    void pushed(const Image aImage, const Count aQueueCount);
    void popped(const Image aImage, const Count aQueueCount);
    void taken(const Image aImage, const Count aQueueCount);
    void finished();

public: // const
    Size scaleTo() const;

public: // non-const
    virtual Image take();
    void scaleTo(const Size sz);


public: // pointer
    const QDir dir() const;


private:
    const QDir cmDir;
    Size mScaleSize=Size(128);
    QList<Image> mImageList;
};
<<<<<<< HEAD
=======

inline Size ryBaseInput::scaleTo() const { return mScaleSize; }
inline void ryBaseInput::scaleTo(const Size sz) { mScaleSize = sz; }
inline const QDir ryBaseInput::dir() const { return cmDir; }


>>>>>>> 4e13dff (Refactor FaceWidget & others.)
