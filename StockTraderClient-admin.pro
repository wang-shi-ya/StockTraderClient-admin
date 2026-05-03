QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Qt6 + 某些 MinGW 工具链组合下会因 Qt6EntryPoint 触发 __imp___argc 链接失败。
# 先禁用 entrypoint 并改为 console 子系统以保证可链接运行。
win32:greaterThan(QT_MAJOR_VERSION, 5) {
    CONFIG -= entrypoint
    CONFIG += console
}

TARGET = StockTraderClient-admin
TEMPLATE = app

INCLUDEPATH += $$PWD/head \
              $$PWD/../StockTraderClient/head

SOURCES += \
    source/main.cpp \
    source/adminlogindialog.cpp \
    source/admindbmanager.cpp \
    source/adminmainwindow.cpp \
    source/barchartwidget.cpp \
    source/paginationhelper.cpp \
    source/tablehelper.cpp \
    source/dialoghelper.cpp \
    ../StockTraderClient/source/httpmanager.cpp

HEADERS += \
    head/adminlogindialog.h \
    head/admindbmanager.h \
    head/adminmainwindow.h \
    head/barchartwidget.h \
    head/paginationhelper.h \
    head/tablehelper.h \
    head/dialoghelper.h \
    ../StockTraderClient/head/httpmanager.h

FORMS += \
    ui/adminlogindialog.ui \
    ui/adminmainwindow.ui

RESOURCES += \
    resources.qrc
