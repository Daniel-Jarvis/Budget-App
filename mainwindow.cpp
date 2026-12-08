#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "expense/categoriesdialog.h"
#include "datamanagement/datamanagement.h"
#include "datamanagement/sqldatamanagement.h"
#include "expense/amortized/amortizedreciptsdisplaydialog.h"
#include "expense/amortized/amortizedreciptmanager.h"
#include "expense/recurring/recurringreciptsdisplaydialog.h"
#include "expense/recurring/recurringreciptmanager.h"
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QParallelAnimationGroup>
#include <QTimer>
#include <QFileDialog>
#include <QThread>
#include <QProgressDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow){

    ui->setupUi(this);
    ui->sidebar->setAttribute(Qt::WA_StyledBackground, true);
    connect(ui->sidebar, &ExpandingSidebar::pageSelected, ui->contentStack, &QStackedWidget::setCurrentIndex);
    connect(ui->actionExpenseCategories, &QAction::triggered, this, &MainWindow::showExpenseCategoryDialog);
    connect(ui->actionAmortizedExpense, &QAction::triggered, this, &MainWindow::showAmortizedReciptsDialog);
    connect(ui->actionRecurringExpense, &QAction::triggered, this, &MainWindow::showRecurringReciptsDialog);
    connect(ui->homePane, &HomePane::backup, this, &MainWindow::backup);

    connect(ui->expensePane, &ExpensePane::initialized, this, [this](){
        updateAmortizedRecipts(AmortizedReciptManager::getRecipts());
        updateRecurringRecipts(RecurringReciptManager::getRecipts());
    });
}

MainWindow::~MainWindow(){
    // save();
    delete ui;
}

void MainWindow::showExpenseCategoryDialog(){
    CategoriesDialog dlg;
    dlg.exec();
}

// void MainWindow::showChart(){
//     if(!chart){
//         chart = new MonthlyExpenditureChart();
//         chart->setWindowTitle("Monthly Expenditures");
//         chart->setAttribute(Qt::WA_DeleteOnClose);
//         connect(chart, &QObject::destroyed, this, [this](){chart = nullptr;});
//     }

//     chart->show();
//     chart->raise();
//     chart->activateWindow();
// }

// void MainWindow::showPie(){
//     if(!pie){
//         qDebug() << "Opening";
//         pie = new MonthlyDistributionPieChart();
//         pie->setWindowTitle("Monthly Expenditures Distrobution");
//         pie->setAttribute(Qt::WA_DeleteOnClose);
//         connect(pie, &QObject::destroyed, this, [this](){pie = nullptr;});
//     }

//     pie->show();
//     pie->raise();
//     pie->activateWindow();

// }

void MainWindow::showAmortizedReciptsDialog(){
    AmortizedReciptsDisplayDialog dlg(nullptr);
    dlg.exec();
    updateAmortizedRecipts(dlg.getNewRecipts());
}

void MainWindow::showRecurringReciptsDialog(){
    RecurringReciptsDisplayDialog dlg(nullptr);
    dlg.exec();
    updateRecurringRecipts(dlg.getNewRecipts());
}

void MainWindow::backup(){
    BackupWorker* worker = DataManagement::getBackupWorker();
    if(!worker->isValid()){
        QMessageBox::information(this,
                                 "Backup",
                                 "Failed to run backup, ensure that backup directory is set.");
        return;
    }

    ui->homePane->setBackupEnabled(false);
    QThread* thread = new QThread;
    worker->moveToThread(thread);

    QProgressDialog* progressDlg = new QProgressDialog("Backing up files...","Cancel", 0, 100, this);
    progressDlg->setWindowModality(Qt::ApplicationModal);
    progressDlg->setMinimumDuration(0);

    connect(thread, &QThread::started, worker, &BackupWorker::proccess);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);
    connect(worker, &BackupWorker::finished, thread, &QThread::quit);
    connect(worker, &BackupWorker::finished, worker, &BackupWorker::deleteLater);
    connect(worker, &BackupWorker::finished, this, [this]{ui->homePane->setBackupEnabled(true);});
    connect(worker, &BackupWorker::progress, progressDlg, &QProgressDialog::setValue);
    connect(worker, &BackupWorker::finished, progressDlg, &QProgressDialog::close);
    connect(worker, &BackupWorker::finished, this,
            [=](bool success)
            {
                QMessageBox::information(this,
                                         "Backup",
                                         success ? "Backup completed!"
                                                 : "Backup failed or canceled.");
            });

    thread->start();

}

void MainWindow::save(){
    ui->expensePane->save();
    ui->incomePane->save();
    AmortizedReciptManager::save();
    RecurringReciptManager::save();
}

void MainWindow::updateAmortizedRecipts(QList<QSharedPointer<AmortizedRecipt>> recipts){
    for(int i=0; i<recipts.length(); i++){
        bool updated = false;
        QSharedPointer<AmortizedRecipt> amortizedRecipt = recipts[i];

        QDate endDate = AmortizedReciptManager::addDate(amortizedRecipt->amortizationPeriod, amortizedRecipt->date, amortizedRecipt->length-1);
        QDate nextDate = AmortizedReciptManager::addDate(amortizedRecipt->amortizationPeriod, amortizedRecipt->date, amortizedRecipt->amortizationsPassed);

        while(nextDate <= QDate::currentDate() && nextDate <= endDate){
            updated = true;

            QSharedPointer<Recipt> newRecipt = AmortizedReciptManager::createNewRecipt(amortizedRecipt, nextDate);
            ui->expensePane->addRecipt(newRecipt);
            SqlDataManagement::saveReceipt(newRecipt);

            amortizedRecipt->amortizationsPassed++;
            if(amortizedRecipt->amortizationsPassed == amortizedRecipt->length){
                amortizedRecipt->isDone = true;
                AmortizedReciptManager::makeHistoric(amortizedRecipt);
            }

            nextDate = AmortizedReciptManager::addDate(amortizedRecipt->amortizationPeriod, nextDate);
        }
        if(updated)
            AmortizedReciptManager::updateReceipt(amortizedRecipt);

    }
}

void MainWindow::updateRecurringRecipts(QList<QSharedPointer<RecurringRecipt> > recipts){
    for(int i=0; i<recipts.length(); i++){
        bool updated = false;
        QSharedPointer<RecurringRecipt> recurringRecipt = recipts[i];

        QDate nextDate = RecurringReciptManager::addDate(recurringRecipt, recurringRecipt->date, recurringRecipt->recurrences);

        while(nextDate <= QDate::currentDate()){
            updated = true;
            QSharedPointer<Recipt> newRecipt = RecurringReciptManager::createNewRecipt(recurringRecipt, nextDate);
            ui->expensePane->addRecipt(newRecipt);
            SqlDataManagement::saveReceipt(newRecipt);

            recurringRecipt->recurrences++;

            nextDate = RecurringReciptManager::addDate(recurringRecipt, nextDate);
        }
        if(updated)
            RecurringReciptManager::updateRecipt(recurringRecipt);
    }
}


