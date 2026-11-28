QT *= gui
TEMPLATE = lib
DEFINES += RYINPUT_LIBRARY

include(../libs.pri)

SOURCES += \
    RyInput.cpp \
    ryBaseInput.cpp \
    ryFilesInput.cpp

HEADERS += \
    ryBaseInput.h \
    ryFilesInput.h \
    ryInput_global.h \
    RyInput.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target
