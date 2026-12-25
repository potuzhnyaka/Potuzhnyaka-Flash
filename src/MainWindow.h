#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QPushButton>
#include "CommandRunner.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    CommandRunner *runner;
    QTextEdit *logOutput;
    QPushButton *btnStop;

    void setupUi();
    void execute(const QString &program, const QStringList &args);
    void executeSudo(const QString &command);
    void flashPartition(const QString &partition, const QStringList &extraArgs = {});
    void logMessage(const QString &text, const QString &color = "#e0e0e0");
};

#endif // MAINWINDOW_H
