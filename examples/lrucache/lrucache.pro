QT -= gui
CONFIG += c++11
DEFINES += QT_NO_FOREACH
SOURCES = \
    main.cpp

include (../../src/src.pri)

HEADERS += \
    lrucache.h
