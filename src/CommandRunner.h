#ifndef COMMANDRUNNER_H
#define COMMANDRUNNER_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QStringList>

class CommandRunner : public QObject {
    Q_OBJECT

public:
    explicit CommandRunner(QObject *parent = nullptr);
    ~CommandRunner();

    bool isRunning() const;
    void run(const QString &program, const QStringList &args);
    void runWithSudo(const QString &password, const QString &command);
    void stop();

signals:
    void started();
    void outputReceived(const QString &text, const QString &color);
    void finished(int exitCode, bool crashed);

private:
    QProcess *process;
};

#endif // COMMANDRUNNER_H
