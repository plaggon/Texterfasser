#include "MainWindow.h"
#include "QtWidgets/QApplication"
#include <QtWidgets/QWidget>
#include <stdio.h>
#include "ui_editorWindow.h"

int main(int argc, char *argv[]) {

    
    QApplication app(argc, argv);

    MainWindow main_widget{};
    main_widget.show();

    return app.exec();
}