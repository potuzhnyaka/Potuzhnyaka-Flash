#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTabWidget>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QLabel>
#include <QInputDialog>
#include <QLineEdit>
#include <QFile>
#include <QColor>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    runner = new CommandRunner(this);
    setupUi();

    connect(runner, &CommandRunner::started, this, [this]() {
        btnStop->setEnabled(true);
    });

    connect(runner, &CommandRunner::outputReceived, this, &MainWindow::logMessage);

    connect(runner, &CommandRunner::finished, this, [this](int, bool) {
        btnStop->setEnabled(false);
    });
}

void MainWindow::setupUi() {
    setWindowTitle("Potuzhnyaka Flash v0.1.0 — Linux Edition");
    resize(760, 540);

    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    QTabWidget *tabs = new QTabWidget(this);

    // ================= TAB 1: ADB & SYSTEM =================
    QWidget *adbTab = new QWidget();
    QVBoxLayout *adbLayout = new QVBoxLayout(adbTab);

    QGroupBox *sysGroup = new QGroupBox("Linux Environment Setup (Requires sudo password)");
    QHBoxLayout *sysLayout = new QHBoxLayout(sysGroup);

    QPushButton *btnInstallTools = new QPushButton("Install ADB & Fastboot");
    QPushButton *btnUdev = new QPushButton("Install udev Rules");
    sysLayout->addWidget(btnInstallTools);
    sysLayout->addWidget(btnUdev);

    QGroupBox *adbGroup = new QGroupBox("ADB Actions");
    QGridLayout *adbGrid = new QGridLayout(adbGroup);

    QPushButton *btnAdbCheck = new QPushButton("Check ADB Devices");
    QPushButton *btnRebootBootloader = new QPushButton("Reboot to Bootloader");
    QPushButton *btnRebootRecovery = new QPushButton("Reboot to Recovery");
    QPushButton *btnSideload = new QPushButton("ADB Sideload (.zip)");

    adbGrid->addWidget(btnAdbCheck, 0, 0);
    adbGrid->addWidget(btnRebootBootloader, 0, 1);
    adbGrid->addWidget(btnRebootRecovery, 1, 0);
    adbGrid->addWidget(btnSideload, 1, 1);

    adbLayout->addWidget(sysGroup);
    adbLayout->addWidget(adbGroup);
    adbLayout->addStretch();

    // ================= TAB 2: FASTBOOT =================
    QWidget *fbTab = new QWidget();
    QVBoxLayout *fbLayout = new QVBoxLayout(fbTab);

    // Info & Navigation
    QGroupBox *fbInfoGroup = new QGroupBox("Device State & Navigation");
    QHBoxLayout *fbInfoLayout = new QHBoxLayout(fbInfoGroup);
    QPushButton *btnFbDevices = new QPushButton("Check Fastboot Devices");
    QPushButton *btnFbInfo = new QPushButton("Get Device Info (getvar all)");
    QPushButton *btnFbReboot = new QPushButton("Reboot System");
    fbInfoLayout->addWidget(btnFbDevices);
    fbInfoLayout->addWidget(btnFbInfo);
    fbInfoLayout->addWidget(btnFbReboot);

    // Partition Flashing
    QGroupBox *flashGroup = new QGroupBox("Flash Partition Images (.img)");
    QGridLayout *flashGrid = new QGridLayout(flashGroup);
    QPushButton *btnFlashBoot = new QPushButton("Flash Boot");
    QPushButton *btnFlashInitBoot = new QPushButton("Flash Init_Boot");
    QPushButton *btnFlashRecovery = new QPushButton("Flash Recovery");
    QPushButton *btnFlashSuper = new QPushButton("Flash Super");
    QPushButton *btnFlashVerity = new QPushButton("Flash VBMeta (Disable Verity)");

    flashGrid->addWidget(btnFlashBoot, 0, 0);
    flashGrid->addWidget(btnFlashInitBoot, 0, 1);
    flashGrid->addWidget(btnFlashRecovery, 0, 2);
    flashGrid->addWidget(btnFlashSuper, 1, 0);
    flashGrid->addWidget(btnFlashVerity, 1, 1, 1, 2);

    // Bootloader Control
    QGroupBox *blGroup = new QGroupBox("Bootloader Control (WARNING: Wipes all user data!)");
    QHBoxLayout *blLayout = new QHBoxLayout(blGroup);
    QPushButton *btnUnlock = new QPushButton("Unlock Bootloader");
    QPushButton *btnLock = new QPushButton("Lock Bootloader");
    btnUnlock->setStyleSheet("color: #ff5252; font-weight: bold;");
    btnLock->setStyleSheet("color: #ff5252; font-weight: bold;");
    blLayout->addWidget(btnUnlock);
    blLayout->addWidget(btnLock);

    fbLayout->addWidget(fbInfoGroup);
    fbLayout->addWidget(flashGroup);
    fbLayout->addWidget(blGroup);
    fbLayout->addStretch();

    tabs->addTab(adbTab, "ADB & System");
    tabs->addTab(fbTab, "Fastboot");

    // ================= OUTPUT LOG =================
    QLabel *logLabel = new QLabel("Console Output:");
    logOutput = new QTextEdit(this);
    logOutput->setReadOnly(true);
    logOutput->setStyleSheet("background-color: #1e1e1e; color: #e0e0e0; font-family: monospace;");

    QHBoxLayout *bottomLayout = new QHBoxLayout();
    QPushButton *btnClearLog = new QPushButton("Clear Log");
    btnStop = new QPushButton("Stop Current Command");
    btnStop->setEnabled(false);
    btnStop->setStyleSheet("QPushButton:enabled { background-color: #c62828; color: white; font-weight: bold; }");

    bottomLayout->addWidget(btnClearLog);
    bottomLayout->addStretch();
    bottomLayout->addWidget(btnStop);

    mainLayout->addWidget(tabs);
    mainLayout->addWidget(logLabel);
    mainLayout->addWidget(logOutput);
    mainLayout->addLayout(bottomLayout);
    setCentralWidget(central);

    // ================= BUTTON CONNECTIONS =================
    // System Setup (Auto-detects apt, pacman, or dnf)
    connect(btnInstallTools, &QPushButton::clicked, this, [this]() {
        QString installCmd;
        if (QFile::exists("/usr/bin/apt")) {
            installCmd = "apt update && apt install -y android-sdk-platform-tools";
        } else if (QFile::exists("/usr/bin/pacman")) {
            installCmd = "pacman -Sy --noconfirm android-tools";
        } else if (QFile::exists("/usr/bin/dnf")) {
            installCmd = "dnf install -y android-tools";
        } else {
            QMessageBox::warning(this, "Unsupported Distro",
                "Could not detect apt, pacman, or dnf. Please install 'android-tools' manually.");
            return;
        }
        executeSudo(installCmd);
    });

    connect(btnUdev, &QPushButton::clicked, this, [this]() {
        QString udevCmd =
            "cat << 'EOF' > /etc/udev/rules.d/51-android.rules\n"
            "SUBSYSTEM==\"usb\", ATTR{idVendor}==\"18d1\", MODE=\"0666\", GROUP=\"plugdev\"\n"
            "SUBSYSTEM==\"usb\", ATTR{idVendor}==\"2717\", MODE=\"0666\", GROUP=\"plugdev\"\n"
            "SUBSYSTEM==\"usb\", ATTR{idVendor}==\"04e8\", MODE=\"0666\", GROUP=\"plugdev\"\n"
            "SUBSYSTEM==\"usb\", ATTR{idVendor}==\"2a70\", MODE=\"0666\", GROUP=\"plugdev\"\n"
            "SUBSYSTEM==\"usb\", ATTR{idVendor}==\"22b8\", MODE=\"0666\", GROUP=\"plugdev\"\n"
            "SUBSYSTEM==\"usb\", ATTR{idVendor}==\"0bb4\", MODE=\"0666\", GROUP=\"plugdev\"\n"
            "SUBSYSTEM==\"usb\", ATTR{idVendor}==\"12d1\", MODE=\"0666\", GROUP=\"plugdev\"\n"
            "SUBSYSTEM==\"usb\", ATTR{idVendor}==\"19d2\", MODE=\"0666\", GROUP=\"plugdev\"\n"
            "SUBSYSTEM==\"usb\", ATTR{idVendor}==\"2b4c\", MODE=\"0666\", GROUP=\"plugdev\"\n"
            "EOF\n"
            "chmod a+r /etc/udev/rules.d/51-android.rules && udevadm control --reload-rules && udevadm trigger";

        executeSudo(udevCmd);
    });

    // ADB
    connect(btnAdbCheck, &QPushButton::clicked, this, [this]() { execute("adb", {"devices", "-l"}); });
    connect(btnRebootBootloader, &QPushButton::clicked, this, [this]() { execute("adb", {"reboot", "bootloader"}); });
    connect(btnRebootRecovery, &QPushButton::clicked, this, [this]() { execute("adb", {"reboot", "recovery"}); });
    connect(btnSideload, &QPushButton::clicked, this, [this]() {
        QString file = QFileDialog::getOpenFileName(this, "Select ZIP Package", "", "ZIP Archives (*.zip)");
        if (!file.isEmpty()) execute("adb", {"sideload", file});
    });

    // Fastboot
    connect(btnFbDevices, &QPushButton::clicked, this, [this]() { execute("fastboot", {"devices"}); });
    connect(btnFbInfo, &QPushButton::clicked, this, [this]() { execute("fastboot", {"getvar", "all"}); });
    connect(btnFbReboot, &QPushButton::clicked, this, [this]() { execute("fastboot", {"reboot"}); });

    // Partition Flashing
    connect(btnFlashBoot, &QPushButton::clicked, this, [this]() { flashPartition("boot"); });
    connect(btnFlashInitBoot, &QPushButton::clicked, this, [this]() { flashPartition("init_boot"); });
    connect(btnFlashRecovery, &QPushButton::clicked, this, [this]() { flashPartition("recovery"); });
    connect(btnFlashSuper, &QPushButton::clicked, this, [this]() { flashPartition("super"); });
    connect(btnFlashVerity, &QPushButton::clicked, this, [this]() {
        flashPartition("vbmeta", {"--disable-verity", "--disable-verification"});
    });

    // Bootloader Lock/Unlock
    connect(btnUnlock, &QPushButton::clicked, this, [this]() {
        if (QMessageBox::warning(this, "Confirm Unlock",
            "Unlocking the bootloader will WIPE ALL USER DATA on your device. Continue?",
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
            execute("fastboot", {"flashing", "unlock"});
        }
    });

    connect(btnLock, &QPushButton::clicked, this, [this]() {
        if (QMessageBox::warning(this, "Confirm Lock",
            "Locking the bootloader with custom firmware installed will BRICK your device! Are you sure?",
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
            execute("fastboot", {"flashing", "lock"});
        }
    });

    // Log & Process Controls
    connect(btnClearLog, &QPushButton::clicked, logOutput, &QTextEdit::clear);
    connect(btnStop, &QPushButton::clicked, runner, &CommandRunner::stop);
}

void MainWindow::execute(const QString &program, const QStringList &args) {
    if (runner->isRunning()) {
        QMessageBox::information(this, "Busy", "Another command is currently running. Please wait or click 'Stop Current Command'.");

        return;
}
runner->run(program, args);
}
void MainWindow::executeSudo(const QString &command) {
if (runner->isRunning()) {
QMessageBox::information(this, "Busy", "Another command is currently running. Please wait or click 'Stop Current Command'.");
return;
}
bool ok = false;
QString password = QInputDialog::getText(
this,
"Administrator Privileges Required",
"Enter your sudo password:",
QLineEdit::Password,
"",
&ok
);
if (ok && !password.isEmpty()) {
runner->runWithSudo(password, command);
}
}
void MainWindow::flashPartition(const QString &partition, const QStringList &extraArgs) {
QString file = QFileDialog::getOpenFileName(this, QString("Select Image for %1").arg(partition), "", "Image Files (*.img)");
if (file.isEmpty()) return;
QStringList args = extraArgs;
args << "flash" << partition << file;
execute("fastboot", args);
}
void MainWindow::logMessage(const QString &text, const QString &color) {
logOutput->setTextColor(QColor(color));
logOutput->append(text);
}