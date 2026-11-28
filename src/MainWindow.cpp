#include "MainWindow.h"
#include "ui_editorWindow.h"

#include "EditorWindow.h"
#include "QtWidgets/QFileDialog"
#include <QtWidgets/QLabel>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <string>
#include <vector>
#include <QDir>
#include <QUrl>
#include <QToolButton>
#include <QList>
#include "Tab.h"
#include <QObject>
#include <iostream>
#include "QtWidgets/QTabBar"

#include <QList>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) 
{
    ui.setupUi(this);

    //delete the dummy tabs from tabWidget
    ui.tabWidget->removeTab(ui.tabWidget->indexOf(ui.start_tab0));
    ui.tabWidget->removeTab(ui.tabWidget->indexOf(ui.start_tab1));

    QWidget *central = new QWidget(this);

    QWidget* plusTab = new QWidget();
    plusTab->setDisabled(true);
    plusTab->hide();
    ui.tabWidget->addTab(plusTab, "");

    QToolButton* plus_sign_button = new QToolButton(plusTab);
    plus_sign_button->setText("+");
    plus_sign_button->setAutoRaise(true);

    ui.tabWidget->tabBar()->setTabButton(ui.tabWidget->indexOf(plusTab), QTabBar::ButtonPosition::RightSide, plus_sign_button);

    connectActions(plus_sign_button);

}

void MainWindow::addEditorTab(QUrl* filePath) {
    EditorTab* editorTab = new EditorTab(filePath);
    ui.tabWidget->insertTab(ui.tabWidget->count() - 1, editorTab, filePath->fileName());
}

void MainWindow::addEmptyEditorTab() {
    EditorTab* editorTab = new EditorTab(nullptr);
    ui.tabWidget->insertTab(ui.tabWidget->count() - 1, editorTab, "new");
}

void MainWindow::removeTab(int index) {
    ui.tabWidget->removeTab(index);
}

void MainWindow::promptOpenImg() {
    QFileDialog dialog(this);
    dialog.setNameFilter(tr("Images (*.png *.xpm *.jpg);"));
    if (dialog.exec()) {
        for (QUrl url : dialog.selectedUrls()) {
            QUrl *url_pointer = new QUrl(url);
            EditorTab* currentTab = dynamic_cast<EditorTab*>(ui.tabWidget->currentWidget());
            if (currentTab != nullptr) {
                currentTab->setCurrentUrl(url_pointer);
                ui.tabWidget->setTabText(ui.tabWidget->currentIndex(), url_pointer->toDisplayString());
            }
        }

    }
}

void MainWindow::promptNewImg() {
    QFileDialog dialog(this);
    dialog.setNameFilter(tr("Images (*.png *.xpm *.jpg);"));
    if (dialog.exec()) {
        for (QUrl url : dialog.selectedUrls()) {
            QUrl *url_pointer = new QUrl(url);
            addEditorTab(url_pointer);
        }

    }
}

void MainWindow::connectActions(QToolButton *plusButton) {
    QObject::connect(plusButton, &QToolButton::clicked, this, &MainWindow::addEmptyEditorTab);
    
    QObject::connect(ui.tabWidget, &QTabWidget::tabCloseRequested, this, &MainWindow::removeTab);

    QObject::connect(ui.button_newFile, &QAction::triggered, this, &MainWindow::promptNewImg);

    QObject::connect(ui.button_openFile, &QAction::triggered, this, &MainWindow::promptOpenImg);

}





