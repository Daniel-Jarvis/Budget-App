#ifndef BACKUPWORKER_H
#define BACKUPWORKER_H

#include <QObject>

class BackupWorker : public QObject
{
    Q_OBJECT
public:
    explicit BackupWorker(const QString& src, const QString& dst, QObject *parent = nullptr);
    bool isValid() const;

signals:
    void progress(int precent);
    void finished(bool success);

public slots:
    void proccess();

private:
    QString source;
    QString destination;
    int count;
    int copied;
    int lastPercent;
    bool copyRecursive(const QString& sourcePath, const QString& destinationPath);
    int countRecurise(const QString& sourcePath);
};

#endif // BACKUPWORKER_H
