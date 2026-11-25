#include "ui_editorTab.h"
#include <QtWidgets/QWidget>
#include <QUrl>
#include <leptonica/allheaders.h>
#include <tesseract/baseapi.h>

class EditorTab : public QWidget{
        Q_OBJECT
    public:
        explicit EditorTab(QUrl* filePath);
        ~EditorTab();
        void setCurrentUrl(QUrl* url);
    private:
        Ui::EditorTab ui;
        QUrl* filePath;
        Pix* currentImageFromPath;

    public slots:
        void generateText();
};