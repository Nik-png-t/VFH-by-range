
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <ros/ros.h>
#include "../window/ui_mainwindow.h"
#include <geometry_msgs/PoseStamped.h>
#include <qwt_plot_grid.h>
#include <qwt_plot_curve.h>
#include <qwt_legend.h>
#include <geometry_msgs/TwistStamped.h>
#include <QtCore/QThread>
#include <QObject>
#include "worker.h"
#include <iostream>
using namespace std;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:

    MainWindow(const ros::NodeHandle &n, const std::string &Name, QWidget *parent = nullptr);
    ~MainWindow();
    void rosNodeInit();
public slots:
    void updated();
    void startWorkInAThread();
    void stopWorkInAThread();
signals:

private:
    Worker *worker;
    long int timerVel = 0, timerCoord = 0;
    int max_y, max_x, min_y, min_x, max_vel_y, max_vel_x, min_vel_x, min_vel_y;
    ros::Subscriber velocitySub, gpsSub;
    geometry_msgs::PoseStamped gpsMsg;
    geometry_msgs::TwistStamped velocityMsg;
    
    void velocityCallback(const geometry_msgs::TwistStamped::ConstPtr& msg);
    void gpsCallback(const geometry_msgs::PoseStamped::ConstPtr& msg);
    void graphicsInit();
    Ui::MainWindow *ui;
    ros::NodeHandle  n;
    std::string name;
    bool                                    is_worker_start;
    QVector<double> xCoord, yCoord, xVel, yVel, timer_velocity, timer_coordinate;
};

#endif // MAINWINDOW_H
