QT += core widgets
CONFIG += c++17 qt console
TARGET = intrava
TEMPLATE = app

SOURCES += src/main.cpp \
           src/NetworkGraph.cpp \
           src/MainWindow.cpp

HEADERS += include/NetworkGraph.h \
           include/MainWindow.h

INCLUDEPATH += include

# For Windows
win32: LIBS += -L"C:/Qt/6.10.2/mingw_64/bin" -lQt6Core -lQt6Widgets -lQt6Gui