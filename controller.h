#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include <QWidget>
#include <QThread>

#include "filewatcherworker.h"
#include "processingworker.h"

class Controller : public QObject
{
    Q_OBJECT
public:
    Controller(const QString &);
    ~Controller() override;

//public slots:
//    void operateTimer(bool checked);

    void setIsProcessing(bool newIsProcessing);

signals:
    void handleResultsReadyCheck(const QString &);

    void operateCheck();
    void operatePath(const QString &);

    void handleResultsTimeCorrectedByAlpha(const QMap<QString, QList<QPointF>> &, const QMap<QString, QStringList> &text);
    void handleResultsEnergyByAlpha(const QMap<QString, QList<QPointF>> &data, const QMap<QString, QStringList> &text);
    void handleResultsProcessing(const QMap<QString, double> &data, double t, const QMap<QString, double> &countersA, const QMap<QString, double> &countersG);

    void operateS(const QString &);
    void operateReset();

private:
    bool m_isProcessing{false};
    QThread *m_fileWatcherThread;
    FileWatcherWorker *m_fileWatcherWorker;
    QThread *m_processingThread;
    ProcessingWorker *m_processingWorker;
};

#endif // CONTROLLER_H
