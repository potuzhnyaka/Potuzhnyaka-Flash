#include "CommandRunner.h"

CommandRunner::CommandRunner(QObject *parent) : QObject(parent) {
    process = new QProcess(this);

    connect(process, &QProcess::started, this, &CommandRunner::started);

    connect(process, &QProcess::readyReadStandardOutput, this, [this]() {
        QString out = QString::fromUtf8(process->readAllStandardOutput()).trimmed();
        if (!out.isEmpty()) {
            emit outputReceived(out, "#e0e0e0");
        }
    });

    connect(process, &QProcess::readyReadStandardError, this, [this]() {
        QString err = QString::fromUtf8(process->readAllStandardError()).trimmed();
        // Фильтруем стандартный запрос пароля от sudo -S, чтобы не засорять лог
        if (!err.isEmpty() && !err.contains("[sudo] password")) {
            emit outputReceived(err, "#ffb74d");
        }
    });

    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this](int exitCode, QProcess::ExitStatus status) {
        bool crashed = (status != QProcess::NormalExit);
        if (!crashed) {
            emit outputReceived(QString("--- Command finished (exit code: %1) ---\n").arg(exitCode), "#81c784");
        } else {
            emit outputReceived("--- Command terminated ---\n", "#ff5252");
        }
        emit finished(exitCode, crashed);
    });

    connect(process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError) {
        emit outputReceived(QString("[Error] Failed to run command: %1\n").arg(process->errorString()), "#ff5252");
        emit finished(-1, true);
    });
}

CommandRunner::~CommandRunner() {
    stop();
}

bool CommandRunner::isRunning() const {
    return process->state() != QProcess::NotRunning;
}

void CommandRunner::run(const QString &program, const QStringList &args) {
    if (isRunning()) return;

    emit outputReceived(QString("> %1 %2").arg(program, args.join(" ")), "#64b5f6");
    process->start(program, args);
}

void CommandRunner::runWithSudo(const QString &password, const QString &command) {
    if (isRunning()) return;

    emit outputReceived(QString("> sudo %1").arg(command), "#64b5f6");
    // -S читает пароль из stdin, -p "" убирает лишний текст приглашения
    process->start("sudo", {"-S", "-p", "", "sh", "-c", command});

    if (process->waitForStarted(2000)) {
        process->write((password + "\n").toUtf8());
        process->closeWriteChannel();
    }
}

void CommandRunner::stop() {
    if (isRunning()) {
        emit outputReceived("[!] Stopping process...", "#ff5252");
        process->terminate();
        if (!process->waitForFinished(1500)) {
            process->kill();
        }
    }
}
