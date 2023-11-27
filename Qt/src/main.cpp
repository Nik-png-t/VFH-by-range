#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ros::init(argc, argv, "graphics_node");
	ros::NodeHandle n;
    ros::Rate rate(6);
    const std::string name = "VFH-algoritms Graphics";
    MainWindow w(n, name);
    w.show();
    
    return a.exec();
}