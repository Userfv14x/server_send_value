QT = core sql network widgets

CONFIG += c++11 cmdline

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        broadcaster.cpp \
        clienthandler.cpp \
        dabasemanager.cpp \
        dataprocessor.cpp \
        main.cpp \
        mainwindowserver.cpp \
        server.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    broadcaster.h \
    clienthandler.h \
    common.h \
    dabasemanager.h \
    dataprocessor.h \
    mainwindowserver.h \
    server.h
