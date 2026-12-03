QT *= core
QT *= gui
QT *= widgets

include(../desktop.pri)

SOURCES += \
    RYApplication.cpp \
    main.cpp \
    RYMainWindow.cpp \

HEADERS += \
    RYApplication.h \
    RYMainWindow.h \

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

LIBS *= -L$$DESTDIR
<<<<<<< HEAD
<<<<<<< HEAD
LIBS *= -lirBase -lirLog -lirMatGeo  -lirColor -lirImage
LIBS *= -lirqWidgets
=======
LIBS *= -lirBase -lirLog -lirMatGeo -lirqWidgets -lirColor -lirImage
>>>>>>> cd11ad7 (Refactor Image & Id.)
=======
LIBS *= -lirBase -lirLog -lirMatGeo  -lirColor -lirImage
LIBS *= -lirqWidgets
>>>>>>> 4e13dff (Refactor FaceWidget & others.)
LIBS *= -lryWidgets -lryInput

message(===RYscreen.pro: DESTDIR=$$DESTDIR LIBS=$$LIBS)



