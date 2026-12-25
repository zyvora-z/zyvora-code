#include "systemmonitor.h"
#include <QStorageInfo>
#include <QSysInfo>
#include <QDir>
#include <QDebug>
static ULONGLONG ft(const FILETIME& t) { ULARGE_INTEGER u; u.LowPart=t.dwLowDateTime; u.HighPart=t.dwHighDateTime; return u.QuadPart; }
SystemMonitor::Snapshot SystemMonitor::sample() {
    Snapshot s;
    MEMORYSTATUSEX mem{}; mem.dwLength=sizeof(mem);
    if (GlobalMemoryStatusEx(&mem)) { s.totalMemory=mem.ullTotalPhys; s.usedMemory=mem.ullTotalPhys-mem.ullAvailPhys; s.memory=mem.dwMemoryLoad; }
    FILETIME idle{},kernel{},user{};
    if (GetSystemTimes(&idle,&kernel,&user)) {
        const auto i=ft(idle), k=ft(kernel), u=ft(user);
        if (hasPrevious_) {
            const auto di=i-prevIdle_, dk=k-prevKernel_, du=u-prevUser_;
            const auto total=(dk+du);
            if (total) s.cpu=100.0*double(total-di)/double(total);
        }
        prevIdle_=i; prevKernel_=k; prevUser_=u; hasPrevious_=true;
    }
    QStorageInfo disk(QDir::rootPath());
    if (disk.isValid() && disk.isReady()) { s.totalDisk=disk.bytesTotal(); s.freeDisk=disk.bytesAvailable(); }
    return s;
}
QString SystemMonitor::computerName() const {
    wchar_t name[MAX_COMPUTERNAME_LENGTH+1]{}; DWORD size=MAX_COMPUTERNAME_LENGTH+1;
    return GetComputerNameW(name,&size) ? QString::fromWCharArray(name) : QStringLiteral("Unknown");
}
QString SystemMonitor::windowsVersion() const {
    return QStringLiteral("Windows %1 (%2-bit)").arg(QSysInfo::productVersion(), QString::number(QSysInfo::currentCpuArchitecture().contains("64")?64:32));
}
