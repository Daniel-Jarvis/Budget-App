#include "backupworker.h"
#include <QDir>
#include <QSaveFile>
#include <QTextStream>

BackupWorker::BackupWorker(const QString& src, const QString& dst, QObject *parent)
    : QObject{parent}, source(src), destination(dst), count(0), copied(0), lastPercent(0){

}

bool BackupWorker::isValid() const{
    return !source.isEmpty() && !destination.isEmpty();
}

void BackupWorker::proccess(){
    count = countRecurise(source);
    bool success = true;
    if(count > 0)
        success = copyRecursive(source, destination);
    emit finished(success);
}

int BackupWorker::countRecurise(const QString &sourcePath){
    int running = 0;
    QDir dir(sourcePath);

    QFileInfoList entries = dir.entryInfoList(QDir::NoDotAndDotDot | QDir::Files | QDir::Dirs);
    for(auto it = entries.begin(); it != entries.end(); it++){
        if((*it).isDir()){
            running += countRecurise((*it).absoluteFilePath());
        } else {
            running++;
        }
    }
    return running;
}

bool BackupWorker::copyRecursive(const QString& sourcePath, const QString& destinationPath){
    QDir sourceDir(sourcePath);
    if(!sourceDir.exists())
        return false;

    QDir targetDir(destinationPath);
    if(!targetDir.exists()){
        if(!targetDir.mkpath("."))
            return false;
    }

    QFileInfoList entries = sourceDir.entryInfoList(QDir::NoDotAndDotDot | QDir::Files | QDir::Dirs);

    for (auto it = entries.begin(); it != entries.end(); it++) {
        auto entry = *it;
        QString srcItemPath = entry.absoluteFilePath();
        QString dstItemPath = destinationPath + "/" + entry.fileName();

        if (entry.isDir()) {
            if (!copyRecursive(srcItemPath, dstItemPath))
                return false;
        } else {
            if (QFile::exists(dstItemPath))
                QFile::remove(dstItemPath);

            if (!QFile::copy(srcItemPath, dstItemPath))
                return false;

            copied++;
            int percent = (copied*100) / count;
            if(percent > lastPercent){
                lastPercent = percent;
                emit progress(percent);
            }
        }
    }

    return true;
}
