#include <QApplication>
#include "MainWindow.h"
#include <iostream>
#include <QMessageBox>

int main(int argc, char *argv[]) {
    try {
        QApplication app(argc, argv);
        MainWindow window;
        window.show();
        window.raise();
        window.activateWindow();
        QMessageBox::information(nullptr, "App Started", "The GUI application has started. The window should be visible now.");
        std::cout << "Window shown, starting event loop..." << std::endl;
        return app.exec();
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown exception" << std::endl;
        return 1;
    }
}
