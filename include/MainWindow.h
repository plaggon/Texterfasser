#include <QtWidgets/QMainWindow>
#include "ui_editorWindow.h"
#include <QString>

class MainWindow : public QMainWindow {


        Q_OBJECT 
    public: 
        explicit MainWindow(QWidget *parent = nullptr);

    private:

        Ui::EditorWindow ui;
        void connectActions(QToolButton *plusButton);               //take in pointers to variables not defined in the members

    public slots:
        void addEmptyEditorTab();
        void addEditorTab(QUrl* filePath);
        void removeTab(int index);
        void promptOpenImg();
        void promptNewImg();

};