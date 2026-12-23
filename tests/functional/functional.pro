QT -= gui
# A binary called 'functional' in the build folder shadows the <functional> header
TARGET = tst_orderedmap
SOURCES = \
    testorderedmap.cpp

QT += testlib
CONFIG += c++11
DEFINES += QT_NO_FOREACH

include (../../src/src.pri)
