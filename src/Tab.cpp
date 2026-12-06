#include "Tab.h"
#include <QUrl>
#include <string>
#include <QFile>
#include "ui_editorTab.h"
#include <thread>
#include "MainWindow.h"
#include <QMetaObject>

EditorTab::EditorTab(QUrl* filePath = nullptr) {

    ui.setupUi(this);
    
    setCurrentUrl(filePath);

    QObject::connect(ui.generateButton, &QPushButton::clicked, this, &EditorTab::generateText);
}

EditorTab::~EditorTab() {
    delete filePath;
    pixDestroy(&currentImageFromPath);
}

void EditorTab::setCurrentUrl(QUrl* url_pointer) {

    filePath = url_pointer;

    if (filePath != nullptr) {
        currentImageFromPath = pixRead(filePath->toLocalFile().toStdString().c_str());
    }
    
    else {
        currentImageFromPath = nullptr;
    }

    
}

void EditorTab::generateText() {

    if (currentImageFromPath == nullptr) return;

    std::thread worker{asyncTesseractCall, currentImageFromPath, this->ui.textEdit};

    worker.detach();

    //asyncTesseractCall(currentImageFromPath);

    //std::thread worker(&EditorTab::asyncTesseractCall, this, std::ref(currentImageFromPath));
    //worker.detach();

    //worker.detach();
}



void asyncTesseractCall(Pix* img, QTextEdit* txt_edit) {
    char *outText;

    tesseract::TessBaseAPI *api = new tesseract::TessBaseAPI();
    
    if (api->Init(TESSDATA_PATH, "eng")) {
        fprintf(stderr, "Could not initialize tesseract.\n");
        exit(1);
    }

    api->SetImage(img);

    outText = api->GetUTF8Text();

    QString qText = QString(outText);
    QString &qTextr = qText;
    
    QMetaObject::invokeMethod(txt_edit, "setPlainText", Qt::QueuedConnection, qTextr);
    //ui.textEdit->setPlainText(outText);
    //printf(outText);

    api->End();
    delete api;
    delete [] outText;
}

