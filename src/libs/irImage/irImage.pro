QT += gui \
    widgets
TEMPLATE = lib
DEFINES += IRIMAGE_LIBRARY

include(../libs.pri)

SOURCES += \
    Image.cpp \
    ImageGallery.cpp \
    MainWindowImageGallery.cpp \
    Pixmap.cpp \
    irImage.cpp

HEADERS += \
    Image.h \
    ImageGallery.h \
    MainWindowImageGallery.h \
    Pixmap.h \
    irImage_global.h \
    irImage.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target
