#include "mainwindow.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QPushButton>
#include <QDateTime>
#include <QStyle>
#include <QPainter>
#include <QPixmap>
#include <QStatusBar>
#include <QTimer>
#include <QStorageInfo>
static const char *STYLE = R"(
QMainWindow,QWidget#root{background:#090b10;color:#e9edf5;font-family:'Segoe UI';}
QFrame#sidebar{background:#0e1119;border-right:1px solid #202634;}
QLabel#brand{font-size:21px;font-weight:800;color:#f5f6fa;letter-spacing:2px;}
QLabel#muted{color:#8993a5;font-size:12px;}
QLabel#section{color:#f4f5f8;font-size:17px;font-weight:700;}
QFrame#panel{background:#121722;border:1px solid #252d3b;border-radius:14px;}
QLabel#metric{font-size:30px;font-weight:750;color:#fff;}
QLabel#accent{color:#ff4057;font-weight:700;}
QProgressBar{background:#252c39;border:0;border-radius:5px;height:9px;text-align:center;}
QProgressBar::chunk{background:#f13b55;border-radius:5px;}
QPushButton{background:transparent;color:#9da7b8;border:0;border-radius:8px;padding:11px;text-align:left;}
QPushButton:hover{background:#1b2230;color:#fff;}
QPushButton#active{background:#291923;color:#ff5368;font-weight:700;}
QStatusBar{background:#0e1119;color:#7f899a;border-top:1px solid #202634;}
)");
static QFrame *makePanel(const QString &title, QLabel **value, QProgressBar **bar) {
    auto *f=new QFrame; f->setObjectName("panel");
    auto *l=new QVBoxLayout(f); l->setContentsMargins(20,18,20,18); l->setSpacing(12);
    auto *t=new QLabel(title); t->setObjectName("muted"); l->addWidget(t);
    *value=new QLabel("--"); (*value)->setObjectName("metric"); l->addWidget(*value);
    *bar=new QProgressBar; (*bar)->setRange(0,100); (*bar)->setValue(0); l->addWidget(*bar);
    return f;
}
MainWindow::MainWindow(QWidget *parent):QMainWindow(parent) {
    setWindowTitle("Zyvora Core"); resize(1120,720); setMinimumSize(900,600); setStyleSheet(STYLE);
    auto *root=new QWidget; root->setObjectName("root"); setCentralWidget(root);
    auto *outer=new QHBoxLayout(root); outer->setContentsMargins(0,0,0,0); outer->setSpacing(0);
    auto *side=new QFrame; side->setObjectName("sidebar"); side->setFixedWidth(220);
    auto *sl=new QVBoxLayout(side); sl->setContentsMargins(18,26,18,18);
    auto *brand=new QLabel("ZYVORA"); brand->setObjectName("brand"); sl->addWidget(brand);
    auto *sub=new QLabel("CORE  /  SYSTEM CONTROL"); sub->setObjectName("muted"); sl->addWidget(sub); sl->addSpacing(34);
    auto *dash=new QPushButton("▦   Dashboard"); dash->setObjectName("active"); sl->addWidget(dash);
    auto *monitor=new QPushButton("◉   Performance"); sl->addWidget(monitor);
    auto *process=new QPushButton("▤   Processes"); process->setToolTip("Process manager is planned for a later release."); sl->addWidget(process);
    auto *startup=new QPushButton("◷   Startup apps"); startup->setToolTip("Startup manager is planned for a later release."); sl->addWidget(startup);
    auto *storage=new QPushButton("▱   Storage"); storage->setToolTip("Storage details are shown on the dashboard."); sl->addWidget(storage);
    sl->addStretch();
    auto *ver=new QLabel("ZYVORA CORE  •  v1.0.0"); ver->setObjectName("muted"); sl->addWidget(ver);
    outer->addWidget(side);
    auto *content=new QWidget; auto *cl=new QVBoxLayout(content); cl->setContentsMargins(30,26,30,24); cl->setSpacing(20); outer->addWidget(content,1);
    auto *top=new QHBoxLayout; auto *heading=new QVBoxLayout;
    auto *title=new QLabel("System overview"); title->setObjectName("section"); heading->addWidget(title);
    auto *desc=new QLabel("Live performance and device information"); desc->setObjectName("muted"); heading->addWidget(desc);
    top->addLayout(heading); top->addStretch();
    hostValue_=new QLabel; hostValue_->setObjectName("accent"); top->addWidget(hostValue_,0,Qt::AlignVCenter); cl->addLayout(top);
    auto *grid=new QGridLayout; grid->setSpacing(16);
    grid->addWidget(makePanel("CPU UTILIZATION",&cpuValue_,&cpuBar_),0,0);
    grid->addWidget(makePanel("MEMORY USAGE",&ramValue_,&ramBar_),0,1);
    grid->addWidget(makePanel("SYSTEM DRIVE",&diskValue_,&diskBar_),0,2);
    cl->addLayout(grid);
    auto *info=new QFrame; info->setObjectName("panel"); auto *il=new QVBoxLayout(info); il->setContentsMargins(22,20,22,20);
    auto *it=new QLabel("DEVICE INFORMATION"); it->setObjectName("muted"); il->addWidget(it);
    auto *machine=new QLabel("Computer: "+monitor_.computerName()+"     •     "+monitor_.windowsVersion()); machine->setStyleSheet("font-size:15px;font-weight:600;"); il->addWidget(machine);
    auto *note=new QLabel("Monitoring uses native Windows APIs. More management tools will be added in upcoming releases."); note->setObjectName("muted"); note->setWordWrap(true); il->addWidget(note);
    cl->addWidget(info); cl->addStretch();
    statusBar()->showMessage("Ready  •  Local monitoring enabled");
    auto *timer=new QTimer(this); connect(timer,&QTimer::timeout,this,&MainWindow::refresh); timer->start(1000); refresh();
}
void MainWindow::refresh() {
    const auto s=monitor_.sample();
    cpuValue_->setText(QString::number(s.cpu,'f',0)+"%");
    ramValue_->setText(QString::number(s.memory,'f',0)+"%");
    cpuBar_->setValue(qBound(0,int(s.cpu),100)); ramBar_->setValue(qBound(0,int(s.memory),100));
    const double used=s.totalDisk ? 100.0*double(s.totalDisk-s.freeDisk)/double(s.totalDisk):0;
    diskValue_->setText(QString::number(used,'f',0)+"%");
    diskBar_->setValue(qBound(0,int(used),100));
    const auto gb=[](quint64 n){return QString::number(double(n)/1024.0/1024.0/1024.0,'f',1)+" GB";};
    hostValue_->setText(monitor_.computerName()+"  •  "+QDateTime::currentDateTime().toString("HH:mm:ss"));
    statusBar()->showMessage("RAM "+gb(s.usedMemory)+" / "+gb(s.totalMemory)+"     •     Disk free "+gb(s.freeDisk));
}
