#pragma once
#include <QString>
#include <windows.h>
class SystemMonitor {
public:
    struct Snapshot { double cpu=0; double memory=0; quint64 totalMemory=0; quint64 usedMemory=0; quint64 freeDisk=0; quint64 totalDisk=0; };
    Snapshot sample();
    QString computerName() const;
    QString windowsVersion() const;
private:
    bool hasPrevious_=false;
    ULONGLONG prevIdle_=0, prevKernel_=0, prevUser_=0;
};
