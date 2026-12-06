#include "MainWindow.h"
#include "QtWidgets/QApplication"
#include <QtWidgets/QWidget>
#include <stdio.h>
#include "ui_editorWindow.h"
#include <thread>

int main(int argc, char *argv[]) {
    
    QApplication app(argc, argv);

    MainWindow main_widget{};
    main_widget.show();

    auto code = app.exec();

    return code;
}