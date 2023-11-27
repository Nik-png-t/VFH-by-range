
#include "mainwindow.h"


MainWindow::MainWindow(const ros::NodeHandle &n, const std::string &Name, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{   
    this->n = n;
    is_worker_start = false;
    name = Name;
    ui->setupUi(this);
    rosNodeInit();
    graphicsInit();
    connect(ui->buttonStart, SIGNAL(clicked()), this, SLOT(startWorkInAThread()));
    connect(ui->buttonStop, SIGNAL(clicked()), this, SLOT(stopWorkInAThread()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::rosNodeInit(){
    velocitySub = n.subscribe("mavros/local_position/velocity_body", 100, &MainWindow::velocityCallback, this);
    gpsSub = n.subscribe("mavros/local_position/pose", 100, &MainWindow::gpsCallback, this);
}

void MainWindow::gpsCallback(const geometry_msgs::PoseStamped::ConstPtr& msg){
    gpsMsg = *msg;
    xCoord.push_back(gpsMsg.pose.position.x);
    yCoord.push_back(gpsMsg.pose.position.y);
    if (max_x < gpsMsg.pose.position.x){max_x = gpsMsg.pose.position.x+1;}
    if (max_y < gpsMsg.pose.position.y){max_y = gpsMsg.pose.position.y+1;}
    if (min_x > gpsMsg.pose.position.x){min_x = gpsMsg.pose.position.x-1;}
    if (min_y > gpsMsg.pose.position.y){min_y = gpsMsg.pose.position.y-1;}
    timerCoord += 1;
    timer_coordinate.push_back(timerCoord);
}

void MainWindow::velocityCallback(const geometry_msgs::TwistStamped::ConstPtr& msg){
    velocityMsg = *msg;
    xVel.push_back(velocityMsg.twist.linear.x);
    yVel.push_back(velocityMsg.twist.linear.y);
    if (max_vel_x < velocityMsg.twist.linear.x){max_vel_x = velocityMsg.twist.linear.x+1;}
    if (max_vel_y < velocityMsg.twist.linear.y){max_vel_y = velocityMsg.twist.linear.y+1;}
    if (min_vel_x > velocityMsg.twist.linear.x){min_vel_x = velocityMsg.twist.linear.x-1;}
    if (min_vel_y > velocityMsg.twist.linear.y){min_vel_y = velocityMsg.twist.linear.y-1;}
    timerVel += 1;
    timer_velocity.push_back(timerVel);
}
void MainWindow::graphicsInit(){
    
}
void MainWindow::updated() {
    ros::spinOnce();
    cout << "update graphs" << endl;
    // Processing code updating plots
    ui->qcpSpeedVersusTimeX->addGraph();
    ui->qcpSpeedVersusTimeX->graph(0)->addData(timer_velocity, xVel);
    ui->qcpSpeedVersusTimeX->replot();
    ui->qcpSpeedVersusTimeX->xAxis->setRange(0, timerVel);ui->qcpSpeedVersusTimeX->yAxis->setRange(min_vel_x, max_vel_x);

    ui->qcpCoordinateVersusTimeX->addGraph();
    ui->qcpCoordinateVersusTimeX->graph(0)->addData(timer_coordinate, xCoord);
    ui->qcpCoordinateVersusTimeX->replot();
    ui->qcpCoordinateVersusTimeX->xAxis->setRange(0, timerCoord);ui->qcpCoordinateVersusTimeX->yAxis->setRange(min_x, max_x);

    ui->qcpSpeedVersusTimeY->addGraph();
    ui->qcpSpeedVersusTimeY->graph(0)->addData(timer_velocity, yVel);
    ui->qcpSpeedVersusTimeY->replot();
    ui->qcpSpeedVersusTimeY->xAxis->setRange(0, timerVel);ui->qcpSpeedVersusTimeY->yAxis->setRange(min_vel_y, max_vel_y);

    ui->qcpCoordinateVersusTimeY->addGraph();
    ui->qcpCoordinateVersusTimeY->graph(0)->addData(timer_coordinate, yCoord);
    ui->qcpCoordinateVersusTimeY->replot();
    ui->qcpCoordinateVersusTimeY->xAxis->setRange(0, timerCoord);ui->qcpCoordinateVersusTimeY->yAxis->setRange(min_y, max_y);

    ui->qcpCoordinate->addGraph();
    ui->qcpCoordinate->graph(0)->addData(xCoord, yCoord);
    ui->qcpCoordinate->replot();
    ui->qcpCoordinate->xAxis->setRange(min_x, max_x);ui->qcpCoordinate->yAxis->setRange(min_y, max_y);
}

void MainWindow::startWorkInAThread() {
    // Create an instance of your woker
    max_y = 3, max_x = 3, min_y = -3, min_x = -3, max_vel_y = 1, max_vel_x = 1, min_vel_x = -1, min_vel_y = -1;
    xCoord.clear(), yCoord.clear(), xVel.clear(), yVel.clear(), timer_velocity.clear(), timer_coordinate.clear();
    ui->qcpCoordinateVersusTimeY->removeGraph(0);
    ui->qcpCoordinate->removeGraph(0);
    ui->qcpSpeedVersusTimeY->removeGraph(0);
    ui->qcpSpeedVersusTimeX->removeGraph(0);
    ui->qcpCoordinateVersusTimeX->removeGraph(0);
    timerCoord = 0;timerVel = 0;
    if (!is_worker_start){
        update();
    worker = new Worker();

    connect(worker, &QThread::finished, worker, &QObject::deleteLater);    
    connect(worker, &Worker::updated, this, &MainWindow::updated);
    worker->start();
    is_worker_start = true;}
}

void MainWindow::stopWorkInAThread(){
    if (is_worker_start){
    cout << "Stopping Worker" << endl;
    worker->terminate();
    is_worker_start = false;
    
    }
}
