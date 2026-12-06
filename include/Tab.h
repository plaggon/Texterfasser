#include "ui_editorTab.h"
#include <QtWidgets/QWidget>
#include <QUrl>
#include <leptonica/allheaders.h>
#include <tesseract/baseapi.h>
#include <future>
#include <QtWidgets/QTextEdit>

class EditorTab : public QWidget{
        Q_OBJECT
    public:
        explicit EditorTab(QUrl* filePath);
        ~EditorTab();
        void setCurrentUrl(QUrl* url);
        //void asyncTesseractCall(Pix* img, std::promise<std::string>&);
    private:
        Ui::EditorTab ui;
        QUrl* filePath;
        Pix* currentImageFromPath;

    public slots:
        void generateText();
};

void asyncTesseractCall(Pix* img, QTextEdit* txt_edit);