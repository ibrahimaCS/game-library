QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/ContenuAdditionnel.cpp \
    src/CsvExporter.cpp \
    src/DLC.cpp \
    src/Game.cpp \
    src/GameFilterProxy.cpp \
    src/JsonIO.cpp \
    src/Library.cpp \
    src/main.cpp \
    src/mainwindow.cpp \
    src/MediaItem.cpp \
    src/Mod.cpp  \
    src/ModGameplay.cpp \
    src/ModGraphique.cpp \
    src/Platform.cpp

HEADERS += \
    headers/ContenuAdditionnel.h \
    headers/CsvExporter.h \
    headers/DLC.h \
    headers/Game.h \
    headers/GameFilterProxy.h \
    headers/JsonIO.h \
    headers/Library.h \
    headers/mainwindow.h \
    headers/MediaItem.h \
    headers/Mod.h  \
    headers/ModGameplay.h \
    headers/ModGraphique.h \
    headers/LibraryIO.h \
    headers/Platform.h

RESOURCES += GameResources.qrc

FORMS += \
    mainwindow.ui

TRANSLATIONS += \
    game-library_fr_FR.ts
CONFIG += lrelease
CONFIG += embed_translations

doc.commands = doxygen $$PWD/Doxyfile
QMAKE_EXTRA_TARGETS += doc

archive.commands = cd $$PWD/.. && tar czf game-library-rendu.tar.gz --exclude=build --exclude=.git game-library/
QMAKE_EXTRA_TARGETS += archive

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
