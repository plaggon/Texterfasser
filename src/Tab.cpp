#include "Tab.h"
#include <QUrl>
#include <string>
#include <QFile>
#include "ui_editorTab.h"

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


    char *outText;

    tesseract::TessBaseAPI *api = new tesseract::TessBaseAPI();
    
    if (api->Init(TESSDATA_PATH, "eng")) {
        fprintf(stderr, "Could not initialize tesseract.\n");
        exit(1);
    }

    api->SetImage(currentImageFromPath);

    outText = api->GetUTF8Text();
    ui.textEdit->setPlainText(outText);

    api->End();
    pixDestroy(&currentImageFromPath);
    delete api;
    delete [] outText;
}

