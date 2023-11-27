/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.8
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTextEdit *textEdit;
    QTextEdit *textEdit_2;
    QPushButton *buttonStop;
    QTextEdit *textEdit_3;
    QTextEdit *textEdit_4;
    QTextEdit *textEdit_5;
    QPushButton *buttonStart;
    QCustomPlot *qcpSpeedVersusTimeX;
    QCustomPlot *qcpCoordinateVersusTimeX;
    QCustomPlot *qcpCoordinateVersusTimeY;
    QCustomPlot *qcpSpeedVersusTimeY;
    QCustomPlot *qcpCoordinate;
    QMenuBar *menubar;
    QMenu *menuGrapics;
    QMenu *menuf;
    QStatusBar *statusbar;
    QToolBar *toolBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->setEnabled(true);
        MainWindow->resize(1747, 761);
        MainWindow->setStyleSheet(QString::fromUtf8("\n"
"color: rgb(78, 154, 6);"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        textEdit = new QTextEdit(centralwidget);
        textEdit->setObjectName(QString::fromUtf8("textEdit"));
        textEdit->setGeometry(QRect(100, 0, 256, 31));
        textEdit->setReadOnly(true);
        textEdit_2 = new QTextEdit(centralwidget);
        textEdit_2->setObjectName(QString::fromUtf8("textEdit_2"));
        textEdit_2->setGeometry(QRect(40, 310, 251, 31));
        textEdit_2->setReadOnly(true);
        buttonStop = new QPushButton(centralwidget);
        buttonStop->setObjectName(QString::fromUtf8("buttonStop"));
        buttonStop->setGeometry(QRect(390, 320, 111, 25));
        textEdit_3 = new QTextEdit(centralwidget);
        textEdit_3->setObjectName(QString::fromUtf8("textEdit_3"));
        textEdit_3->setGeometry(QRect(1120, 0, 256, 31));
        textEdit_3->setReadOnly(true);
        textEdit_4 = new QTextEdit(centralwidget);
        textEdit_4->setObjectName(QString::fromUtf8("textEdit_4"));
        textEdit_4->setGeometry(QRect(530, 0, 256, 31));
        textEdit_4->setReadOnly(true);
        textEdit_5 = new QTextEdit(centralwidget);
        textEdit_5->setObjectName(QString::fromUtf8("textEdit_5"));
        textEdit_5->setGeometry(QRect(520, 310, 251, 31));
        textEdit_5->setReadOnly(true);
        buttonStart = new QPushButton(centralwidget);
        buttonStart->setObjectName(QString::fromUtf8("buttonStart"));
        buttonStart->setGeometry(QRect(390, 10, 111, 25));
        qcpSpeedVersusTimeX = new QCustomPlot(centralwidget);
        qcpSpeedVersusTimeX->setObjectName(QString::fromUtf8("qcpSpeedVersusTimeX"));
        qcpSpeedVersusTimeX->setGeometry(QRect(20, 360, 431, 321));
        qcpSpeedVersusTimeX->setStyleSheet(QString::fromUtf8("color: rgb(85, 87, 83);\n"
"background-color: rgb(233, 185, 110);"));
        qcpCoordinateVersusTimeX = new QCustomPlot(centralwidget);
        qcpCoordinateVersusTimeX->setObjectName(QString::fromUtf8("qcpCoordinateVersusTimeX"));
        qcpCoordinateVersusTimeX->setGeometry(QRect(20, 40, 431, 261));
        qcpCoordinateVersusTimeX->setStyleSheet(QString::fromUtf8("color: rgb(136, 138, 133);\n"
"background-color: rgb(233, 185, 110);"));
        qcpCoordinateVersusTimeY = new QCustomPlot(centralwidget);
        qcpCoordinateVersusTimeY->setObjectName(QString::fromUtf8("qcpCoordinateVersusTimeY"));
        qcpCoordinateVersusTimeY->setGeometry(QRect(460, 40, 421, 261));
        qcpCoordinateVersusTimeY->setStyleSheet(QString::fromUtf8("color: rgb(85, 87, 83);\n"
"background-color: rgb(233, 185, 110);"));
        qcpSpeedVersusTimeY = new QCustomPlot(centralwidget);
        qcpSpeedVersusTimeY->setObjectName(QString::fromUtf8("qcpSpeedVersusTimeY"));
        qcpSpeedVersusTimeY->setGeometry(QRect(460, 360, 421, 321));
        qcpSpeedVersusTimeY->setStyleSheet(QString::fromUtf8("color: rgb(85, 87, 83);\n"
"background-color: rgb(233, 185, 110);"));
        qcpCoordinate = new QCustomPlot(centralwidget);
        qcpCoordinate->setObjectName(QString::fromUtf8("qcpCoordinate"));
        qcpCoordinate->setGeometry(QRect(900, 40, 831, 641));
        qcpCoordinate->setStyleSheet(QString::fromUtf8("color: rgb(85, 87, 83);\n"
"background-color: rgb(233, 185, 110);"));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1747, 22));
        menuGrapics = new QMenu(menubar);
        menuGrapics->setObjectName(QString::fromUtf8("menuGrapics"));
        menuf = new QMenu(menubar);
        menuf->setObjectName(QString::fromUtf8("menuf"));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);
        toolBar = new QToolBar(MainWindow);
        toolBar->setObjectName(QString::fromUtf8("toolBar"));
        MainWindow->addToolBar(Qt::TopToolBarArea, toolBar);

        menubar->addAction(menuGrapics->menuAction());
        menubar->addAction(menuf->menuAction());

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", nullptr));
        textEdit->setHtml(QApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Ubuntu'; font-size:11pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\320\237\320\276\320\273\320\276\320\266\320\265\320\275\320\270\320\265 \320\276\321\202 \320\262\321\200\320\265\320\274\320\265\320\275\320\270 x</p></body></html>", nullptr));
        textEdit_2->setHtml(QApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Ubuntu'; font-size:11pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\320\241\320\272\320\276\321\200\320\276\321\201\321\202\321\214 \320\276\321\202 \320\262\321\200\320\265\320\274\320\265\320\275\320\270 x</p></body></html>", nullptr));
        buttonStop->setText(QApplication::translate("MainWindow", "STOP", nullptr));
        textEdit_3->setHtml(QApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Ubuntu'; font-size:11pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\320\237\320\276\320\273\320\276\320\266\320\265\320\275\320\270\320\265</p></body></html>", nullptr));
        textEdit_4->setHtml(QApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Ubuntu'; font-size:11pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\320\237\320\276\320\273\320\276\320\266\320\265\320\275\320\270\320\265 \320\276\321\202 \320\262\321\200\320\265\320\274\320\265\320\275\320\270 y</p></body></html>", nullptr));
        textEdit_5->setHtml(QApplication::translate("MainWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Ubuntu'; font-size:11pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">\320\241\320\272\320\276\321\200\320\276\321\201\321\202\321\214 \320\276\321\202 \320\262\321\200\320\265\320\274\320\265\320\275\320\270 y</p></body></html>", nullptr));
        buttonStart->setText(QApplication::translate("MainWindow", "START", nullptr));
        menuGrapics->setTitle(QApplication::translate("MainWindow", "Grapics", nullptr));
        menuf->setTitle(QString());
        toolBar->setWindowTitle(QApplication::translate("MainWindow", "toolBar", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
