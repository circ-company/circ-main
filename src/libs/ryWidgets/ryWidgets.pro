QT += widgets
TEMPLATE = lib
DEFINES += RYWIDGETS_LIBRARY

include(../libs.pri)

SOURCES += \
    BaseRYScreen.cpp \
    FaceWidget.cpp \
    ryFaceGrid.cpp \
    ryStatusBar.cpp \
    ryTaskBar.cpp \
    ryTaskButton.cpp \
    ryWidgets.cpp

HEADERS += \
    BaseRYScreen.h \
    FaceWidget.h \
    ryFaceGrid.h \
    ryStatusBar.h \
    ryTaskBar.h \
    ryTaskButton.h \
    ryWidgets_global.h \
    ryWidgets.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

LIBS += -L$$DESTDIR -lirCore -lirColor -lirImage

DEPENDPATH += $$PWD/../irCore
DEPENDPATH += $$PWD/../irColor

