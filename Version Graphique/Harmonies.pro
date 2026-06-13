QT += widgets gui

CONFIG += c++17

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main_qt.cpp \
    mainwindow.cpp \
    hexcell.cpp \
    boardview.cpp \
    centralboardview.cpp \
    animalcardwidget.cpp \
    jeu.cpp \
    joueur.cpp \
    plateau_central.cpp \
    plateau_personnel.cpp \
    case.cpp \
    jeton.cpp \
    motif.cpp \
    carte_animal.cpp \
    calculateur_score.cpp \
    cube_animal.cpp \
    scoresheetwindow.cpp \
    backgroundwidget.cpp

HEADERS += \
    mainwindow.h \
    hexcell.h \
    boardview.h \
    centralboardview.h \
    animalcardwidget.h \
    jeu.h \
    joueur.h \
    plateau_central.h \
    plateau_personnel.h \
    case.h \
    hex.h \
    jeton.h \
    sac.h \
    pioche_animal.h \
    motif.h \
    case_relative.h \
    carte_animal.h \
    cube_animal.h \
    calculateur_score.h \
    scoresheetwindow.h \
    backgroundwidget.cpp \
    include/json.hpp

INCLUDEPATH += include

ICON += Resources/icons/app.icns


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
