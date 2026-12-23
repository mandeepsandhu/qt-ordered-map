QT -= gui
TARGET = bench_orderedmap
SOURCES = \
    benchorderedmap.cpp

QT += testlib
CONFIG += c++11
DEFINES += QT_NO_FOREACH

include (../../src/src.pri)
