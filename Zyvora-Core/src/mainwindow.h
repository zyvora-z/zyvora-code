#pragma once
#include <QMainWindow>
#include <QLabel>
#include <QProgressBar>
#include <QTimer>
#include "systemmonitor.h"
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent=nullptr);
private slots:
    void refresh();
private:
    QLabel *cpuValue_, *ramValue_, *diskValue_, *hostValue_;
    QProgressBar *cpuBar_, *ramBar_, *diskBar_;
    SystemMonitor monitor_;
};
