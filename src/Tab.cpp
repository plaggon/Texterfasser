#include "Tab.h"
#include <QUrl>
#include <string>
#include <QFile>

EditorTab::EditorTab(QUrl* filePath = nullptr) {

    ui.setupUi(this);
    
    if (filePath != nullptr) {
        currentImageFromPath = pixRead(filePath->toLocalFile().toStdString().c_str());

        ui.textEdit->setPlainText(filePath->toString());

        QObject::connect(ui.generateButton, &QPushButton::clicked, this, &EditorTab::generateText);
    }
}

EditorTab::~EditorTab() {
    delete filePath;
    pixDestroy(&currentImageFromPath);
}

void EditorTab::setCurrentUrl(QUrl* url_pointer) {
    //delete filePath;
    filePath = url_pointer;

    if (filePath != nullptr) {

        currentImageFromPath = pixRead(filePath->toLocalFile().toStdString().c_str());
        printf(filePath->toString().toStdString().c_str());
    }
}

void EditorTab::generateText() {
    char *outText;

    tesseract::TessBaseAPI *api = new tesseract::TessBaseAPI();
    
    if (api->Init(TESSDATA_PATH, "eng")) {
        fprintf(stderr, "Could not initialize tesseract.\n");
        exit(1);
    }

    api->SetImage(currentImageFromPath);

    outText = api->GetUTF8Text();
    ui.textEdit->setPlainText(outText);

    printf(outText);

    api->End();
    pixDestroy(&currentImageFromPath);
    delete api;
    delete [] outText;
}

