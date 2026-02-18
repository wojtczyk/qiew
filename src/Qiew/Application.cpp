/******************************************************************************
 * Application.cpp
 *
 * Created on: Feb 8, 2011
 * Copyright Martin Wojtczyk <martin.wojtczyk@gmail.com>
 ******************************************************************************/

#include <QMainWindow>
#include <QFileOpenEvent>
#include <string>
#include "config.h"
#include "Application.h"
#include "MainWindowCtrl.h"
#include "ui_MainWindow.h"

Application::Application(int& argc, char** argv)
    : QApplication(argc, argv),
      mainWindow(NULL),
      uiMainWindow(NULL),
      mainWindowCtrl(NULL) {
  // Set application name and organization for macOS menu bar
  QCoreApplication::setOrganizationName("QiewProject");
  QCoreApplication::setApplicationName("Qiew");

  mainWindow = new QMainWindow();
  uiMainWindow = new Ui::MainWindow();
  uiMainWindow->setupUi(mainWindow);

  // Try to set the menu bar from the UI
  if (uiMainWindow->menubar) {
    uiMainWindow->menubar->setNativeMenuBar(false);
    // Explicitly add menus to the menubar to ensure they appear on macOS
    if (uiMainWindow->menuFile && !uiMainWindow->menubar->actions().contains(
                                      uiMainWindow->menuFile->menuAction()))
      uiMainWindow->menubar->addAction(uiMainWindow->menuFile->menuAction());
    if (uiMainWindow->menuView && !uiMainWindow->menubar->actions().contains(
                                      uiMainWindow->menuView->menuAction()))
      uiMainWindow->menubar->addAction(uiMainWindow->menuView->menuAction());
    if (uiMainWindow->menuHelp && !uiMainWindow->menubar->actions().contains(
                                      uiMainWindow->menuHelp->menuAction()))
      uiMainWindow->menubar->addAction(uiMainWindow->menuHelp->menuAction());
    mainWindow->setMenuBar(uiMainWindow->menubar);
    uiMainWindow->menubar->show();
  } else {
    // Fallback: create a simple menu bar in code
    QMenuBar* fallbackMenuBar = new QMenuBar(mainWindow);
    fallbackMenuBar->setNativeMenuBar(false);
    QMenu* fileMenu = fallbackMenuBar->addMenu("File");
    fileMenu->addAction("Quit", mainWindow, SLOT(close()));
    mainWindow->setMenuBar(fallbackMenuBar);
    fallbackMenuBar->show();
  }

  mainWindowCtrl = new MainWindowCtrl(mainWindow, uiMainWindow);

  if (argc > 1) {
    std::string filename = argv[1];
    mainWindowCtrl->load(filename);
  };

  mainWindow->show();
}

Application::~Application() {};

// Overwrite the Event handler
bool Application::event(QEvent* event) {
  switch (event->type()) {
    // Take care of the Apple openFile event
    case QEvent::FileOpen: {
      std::string filename =
          static_cast<QFileOpenEvent*>(event)->file().toStdString();
      if (mainWindowCtrl != NULL) {
        mainWindowCtrl->load(filename);
      }
      return true;
    }

    default:
      return QApplication::event(event);
  }
};
