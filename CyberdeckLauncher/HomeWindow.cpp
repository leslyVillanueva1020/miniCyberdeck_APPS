#include "HomeWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QDebug>
#include <QMouseEvent>
#include <QIcon>
#include <QPixmap>
#include <QSizePolicy>
#include <QtGlobal>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QCoreApplication>

HomeWindow::HomeWindow(QWidget* parent): QWidget(parent)
{
    setFixedSize(480, 320);

    // Root widget used by QSS for the underwater background
    setObjectName("homeWindow");
    setAttribute(Qt::WA_StyledBackground, true);

    pageStack = new QStackedWidget(this);

    page1 = new QWidget();
    page2 = new QWidget();

    gridApps1 = new QGridLayout();
    gridApps2 = new QGridLayout();

    page1->setLayout(gridApps1);
    page2->setLayout(gridApps2);

    pageStack->addWidget(page1);
    pageStack->addWidget(page2);

    pageStack->setObjectName("pageStack");
    pageStack->setAttribute(Qt::WA_StyledBackground, true);

    page1->setObjectName("launcherPage1");
    page2->setObjectName("launcherPage2");

    page1->setAttribute(Qt::WA_StyledBackground, true);
    page2->setAttribute(Qt::WA_StyledBackground, true);

    page1->installEventFilter(this);
    page2->installEventFilter(this);
    pageStack->installEventFilter(this);

    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(12, 8, 12, 8);
    mainLayout->setSpacing(4);

    notesProcess = new QProcess(this);
    terminalProcess = new QProcess(this);
    systemProcess = new QProcess(this);

    trackingSwipe = false;

    // =====================================================
    // HEADER
    // =====================================================

    QHBoxLayout* header = new QHBoxLayout();
    header->setContentsMargins(4, 0, 4, 0);
    header->setSpacing(8);

    QLabel* appName = new QLabel("AQUARIUM LS");
    QLabel* time = new QLabel("10:34 AM");
    QLabel* battery = new QLabel("87%");

    appName->setObjectName("launcherTitle");
    time->setObjectName("statusTime");
    battery->setObjectName("statusBattery");

    appName->setAlignment(Qt::AlignCenter);
    time->setAlignment(Qt::AlignCenter);
    battery->setAlignment(Qt::AlignCenter);

    /*
     * The reference image only shows the AQUARIUM LS title.
     * Keep time and battery available, but hide them for now.
     * We can show them later if desired.
     */
    time->setVisible(false);
    battery->setVisible(false);

    header->addStretch();
    header->addWidget(appName);
    header->addStretch();

    // =====================================================
    // APP BUTTON SETUP
    // =====================================================

    auto configureAppButton =
        [](QPushButton* button, const QString& iconPath)
    {
        button->setObjectName("appTile");

        button->setIcon(QIcon(iconPath));
        button->setIconSize(QSize(56, 56));

        button->setFixedSize(205, 88);

        button->setSizePolicy(
            QSizePolicy::Fixed,
            QSizePolicy::Fixed
        );

        button->setFocusPolicy(Qt::NoFocus);
        button->setLayoutDirection(Qt::LeftToRight);
    };

    // =====================================================
    // PAGE 1
    // =====================================================

    QPushButton* btnOpenNotes =
        new QPushButton("Notes");

    QPushButton* btnOpenMusic =
        new QPushButton("Music");

    QPushButton* btnOpenBrowser =
        new QPushButton("Browser");

    QPushButton* btnOpenSettings =
        new QPushButton("Settings");

    configureAppButton(
        btnOpenNotes,
        ":/assets/notes_icon.png"
    );

    configureAppButton(
        btnOpenMusic,
        ":/assets/music_icon.png"
    );

    configureAppButton(
        btnOpenBrowser,
        ":/assets/browser_icon.png"
    );

    configureAppButton(
        btnOpenSettings,
        ":/assets/settings_icon.png"
    );

    gridApps1->addWidget(btnOpenNotes, 0, 0);
    gridApps1->addWidget(btnOpenMusic, 0, 1);
    gridApps1->addWidget(btnOpenBrowser, 1, 0);
    gridApps1->addWidget(btnOpenSettings, 1, 1);

    gridApps1->setContentsMargins(8, 8, 8, 8);
    gridApps1->setHorizontalSpacing(12);
    gridApps1->setVerticalSpacing(12);
    gridApps1->setAlignment(Qt::AlignCenter);

    // =====================================================
    // PAGE 2
    // =====================================================

    QPushButton* btnOpenTerminal =
        new QPushButton("Terminal");

    configureAppButton(
        btnOpenTerminal,
        ":/assets/terminal_icon.png"
    );

    gridApps2->addWidget(btnOpenTerminal, 0, 0);

    gridApps2->setContentsMargins(8, 8, 8, 8);
    gridApps2->setHorizontalSpacing(12);
    gridApps2->setVerticalSpacing(12);
    gridApps2->setAlignment(Qt::AlignCenter);

    // Install swipe handling on page widgets and buttons
    for (QWidget* widget : page1->findChildren<QWidget*>()) {
        widget->installEventFilter(this);
    }

    for (QWidget* widget : page2->findChildren<QWidget*>()) {
        widget->installEventFilter(this);
    }

    // =====================================================
    // NAVIGATION
    // =====================================================

    QHBoxLayout* navigationLayout = new QHBoxLayout();

    QPushButton* btnPrev =
        new QPushButton("<");

    QPushButton* btnNext =
        new QPushButton(">");

    btnPrev->setObjectName("navigationButton");
    btnNext->setObjectName("navigationButton");

    QLabel* shellOne = new QLabel();
    QLabel* shellTwo = new QLabel();

    shellOne->setObjectName("pageIndicator");
    shellTwo->setObjectName("pageIndicator");

    shellOne->setFixedSize(24, 24);
    shellTwo->setFixedSize(24, 24);

    shellOne->setAlignment(Qt::AlignCenter);
    shellTwo->setAlignment(Qt::AlignCenter);

    shellOne->setPixmap(
        QPixmap(":/assets/seashell_active.png")
            .scaled(
                QSize(24, 24),
                Qt::KeepAspectRatio,
                Qt::FastTransformation
            )
    );

    shellTwo->setPixmap(
        QPixmap(":/assets/seashell_inactive.png")
            .scaled(
                QSize(24, 24),
                Qt::KeepAspectRatio,
                Qt::FastTransformation
            )
    );

    navigationLayout->addWidget(btnPrev);
    navigationLayout->addStretch();
    navigationLayout->addWidget(shellOne);
    navigationLayout->addWidget(shellTwo);
    navigationLayout->addStretch();
    navigationLayout->addWidget(btnNext);

    // =====================================================
    // MAIN LAYOUT
    // =====================================================

    mainLayout->addLayout(header);
    mainLayout->addWidget(pageStack);
    mainLayout->addLayout(navigationLayout);

    // =====================================================
    // NAVIGATION CONNECTIONS
    // =====================================================

    //enable home button
    enablePhysicalHomeButton();

    connect(
        btnNext,
        &QPushButton::clicked,
        this,
        [this]()
        {
            int nextPage =
                pageStack->currentIndex() + 1;

            if (nextPage < pageStack->count()) {
                pageStack->setCurrentIndex(nextPage);
            }
        }
    );

    connect(
        btnPrev,
        &QPushButton::clicked,
        this,
        [this]()
        {
            int previousPage =
                pageStack->currentIndex() - 1;

            if (previousPage >= 0) {
                pageStack->setCurrentIndex(previousPage);
            }
        }
    );

    connect(
        pageStack,
        &QStackedWidget::currentChanged,
        this,
        [shellOne, shellTwo](int pageIndex)
        {
            if (pageIndex == 0) {
                shellOne->setPixmap(
                    QPixmap(":/assets/seashell_active.png")
                        .scaled(
                            QSize(24, 24),
                            Qt::KeepAspectRatio,
                            Qt::FastTransformation
                        )
                );

                shellTwo->setPixmap(
                    QPixmap(":/assets/seashell_inactive.png")
                        .scaled(
                            QSize(24, 24),
                            Qt::KeepAspectRatio,
                            Qt::FastTransformation
                        )
                );
            }
            else {
                shellOne->setPixmap(
                    QPixmap(":/assets/seashell_inactive.png")
                        .scaled(
                            QSize(24, 24),
                            Qt::KeepAspectRatio,
                            Qt::FastTransformation
                        )
                );

                shellTwo->setPixmap(
                    QPixmap(":/assets/seashell_active.png")
                        .scaled(
                            QSize(24, 24),
                            Qt::KeepAspectRatio,
                            Qt::FastTransformation
                        )
                );
            }
        }
    );

    // =====================================================
    // APP CONNECTIONS
    // =====================================================

    connect(
        btnOpenNotes,
        &QPushButton::clicked,
        this,
        &HomeWindow::openNotesApp
    );

    connect(
        btnOpenTerminal,
        &QPushButton::clicked,
        this,
        &HomeWindow::openTerminalApp
    );

    connect(
        btnOpenSettings,
        &QPushButton::clicked,
        this,
        &HomeWindow::openSystemApp
    );

    // =====================================================
    // MININOTES PROCESS
    // =====================================================

    connect(
        notesProcess,
        &QProcess::started,
        this,
        [this]()
        {
            qDebug() << "MiniNotes started successfully!";
            // hide();
            disablePhysicalHomeButton();
        }
    );

    connect(
        notesProcess,
        &QProcess::errorOccurred,
        this,
        [this](QProcess::ProcessError)
        {
            qDebug() << "MiniNotes failed to start:" << notesProcess->errorString();
            enablePhysicalHomeButton();
        }
    );

    connect(
        notesProcess,
        &QProcess::finished,
        this,
        [this](int exitCode, QProcess::ExitStatus)
        {
            qDebug() << "MiniNotes closed.";
            qDebug() << "Exit code:" << exitCode;
            enablePhysicalHomeButton();
            show();
        }
    );

    // =====================================================
    // MINITERMINAL PROCESS
    // =====================================================

    connect(
        terminalProcess,
        &QProcess::started,
        this,
        [this]()
        {
            qDebug() << "MiniTerminal started successfully!";
            // hide();
            disablePhysicalHomeButton();
        }
    );

    connect(
        terminalProcess,
        &QProcess::errorOccurred,
        this,
        [this](QProcess::ProcessError)
        {
            qDebug() << "MiniTerminal failed to start:" << terminalProcess->errorString();
            enablePhysicalHomeButton();
        }
    );

    connect(
        terminalProcess,
        &QProcess::finished,
        this,
        [this](int exitCode, QProcess::ExitStatus)
        {
            qDebug() << "MiniTerminal closed.";
            qDebug() << "Exit code:" << exitCode;
            enablePhysicalHomeButton();
            show();
        }
    );

    // =====================================================
    // MINISYSTEM PROCESS
    // =====================================================

    connect(
        systemProcess,
        &QProcess::started,
        this,
        [this]()
        {
            qDebug() << "MiniSystem started successfully!";
            // hide();
            disablePhysicalHomeButton();
        }
    );

    connect(
        systemProcess,
        &QProcess::errorOccurred,
        this,
        [this](QProcess::ProcessError)
        {
            qDebug() << "MiniSystem failed to start:" << systemProcess->errorString();
            enablePhysicalHomeButton();
        }
    );

    connect(
        systemProcess,
        &QProcess::finished,
        this,
        [this](int exitCode, QProcess::ExitStatus)
        {
            qDebug() << "MiniSystem closed.";
            qDebug() << "Exit code:" << exitCode;
            enablePhysicalHomeButton();
            show();
        }
    );
}

void HomeWindow::enablePhysicalHomeButton(){

    if (physicalButton){
        return;
    }

    physicalButton = new PhysicalHomeButton(this);

    connect(
        physicalButton,
        &PhysicalHomeButton::longPressed,
        this,
        &HomeWindow::exitHome
    );
}

void HomeWindow::disablePhysicalHomeButton()
{
    if (physicalButton) {
        delete physicalButton;
        physicalButton = nullptr;
    }
}

void HomeWindow::openNotesApp()
{
    if (notesProcess->state() == QProcess::Running) {
        qDebug() << "MiniNotes is already running.";
        return;
    }

    qDebug() << "Open Notes App button clicked!";

    // The launcher executable is inside:
    // CyberdeckLauncher/build/
    QDir repoRoot(QCoreApplication::applicationDirPath());

    // Move from CyberdeckLauncher/build/
    // to miniCyberdeck_APPS/
    repoRoot.cdUp();
    repoRoot.cdUp();

    QString notesWorkingDirectory =
        repoRoot.filePath("MiniNotes");

    QString notesProgram =
        QDir(notesWorkingDirectory).filePath("build/MiniNotes");

#ifdef Q_OS_WIN
    notesProgram += ".exe";
#endif

    if (!QFileInfo::exists(notesProgram)) {
        qWarning() << "MiniNotes executable not found at:"
                   << notesProgram;
        return;
    }

    notesProcess->setWorkingDirectory(notesWorkingDirectory);
    disablePhysicalHomeButton();
    notesProcess->start(notesProgram);

    if (!notesProcess->waitForStarted(1000)) {
        qWarning() << "Failed to start MiniNotes:"
                   << notesProcess->errorString();
    }
}

void HomeWindow::openTerminalApp()
{
    if (terminalProcess->state() == QProcess::Running) {
        qDebug() << "MiniTerminal is already running.";
        return;
    }

    qDebug() << "Open Terminal App button clicked!";

    QDir repoRoot(QCoreApplication::applicationDirPath());

    // CyberdeckLauncher/build/
    repoRoot.cdUp();

    // CyberdeckLauncher/
    repoRoot.cdUp();

    // miniCyberdeck_APPS/miniTerminal/
    QString terminalWorkingDirectory =
        repoRoot.filePath("miniTerminal");

    QString terminalProgram =
        QDir(terminalWorkingDirectory)
            .filePath("build/miniTerminal");

#ifdef Q_OS_WIN
    terminalProgram += ".exe";
#endif

    if (!QFileInfo::exists(terminalProgram)) {
        qWarning() << "MiniTerminal executable not found:"
                   << terminalProgram;
        return;
    }

    terminalProcess->setWorkingDirectory(
        terminalWorkingDirectory
    );

    disablePhysicalHomeButton();

    terminalProcess->start(terminalProgram);

    if (!terminalProcess->waitForStarted(1000)) {
        qWarning() << "Failed to start MiniTerminal:"
                   << terminalProcess->errorString();
    }
}


void HomeWindow::openSystemApp()
{
    if (systemProcess->state() == QProcess::Running) {
        qDebug() << "MiniSystem is already running.";
        return;
    }

    qDebug() << "Open MiniSystem button clicked!";

    QDir repoRoot(QCoreApplication::applicationDirPath());

    // CyberdeckLauncher/build/
    repoRoot.cdUp();

    // CyberdeckLauncher/
    repoRoot.cdUp();

    // miniCyberdeck_APPS/miniSystem/
    QString systemWorkingDirectory =
        repoRoot.filePath("miniSystem");

    QString systemProgram =
        QDir(systemWorkingDirectory)
            .filePath("build/miniSystem");

#ifdef Q_OS_WIN
    systemProgram += ".exe";
#endif

    if (!QFileInfo::exists(systemProgram)) {
        qWarning() << "MiniSystem executable not found:" << systemProgram;
        return;
    }

    systemProcess->setWorkingDirectory(
        systemWorkingDirectory
    );

    disablePhysicalHomeButton();

    systemProcess->start(systemProgram);

    if (!systemProcess->waitForStarted(1000)) {
        qWarning() << "Failed to start MiniSystem:" << systemProcess->errorString();
    }
}

void HomeWindow::exitHome()
{
    qDebug() << "Exiting Aquarium LS...";
    QCoreApplication::quit();
}

bool HomeWindow::eventFilter(
    QObject* watched,
    QEvent* event
)
{
    Q_UNUSED(watched);

    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent* mouseEvent =
            static_cast<QMouseEvent*>(event);

        if (mouseEvent->button() == Qt::LeftButton) {
            swipeStart =
                mouseEvent->globalPosition().toPoint();

            trackingSwipe = true;
        }

        return false;
    }

    if (event->type() == QEvent::MouseButtonRelease) {
        QMouseEvent* mouseEvent =
            static_cast<QMouseEvent*>(event);

        if (
            !trackingSwipe ||
            mouseEvent->button() != Qt::LeftButton
        ) {
            return false;
        }

        QPoint swipeEnd =
            mouseEvent->globalPosition().toPoint();

        int horizontalDistance =
            swipeEnd.x() - swipeStart.x();

        int verticalDistance =
            swipeEnd.y() - swipeStart.y();

        trackingSwipe = false;

        const int minimumSwipeDistance = 70;

        if (
            qAbs(horizontalDistance) <
            minimumSwipeDistance
        ) {
            return false;
        }

        if (
            qAbs(horizontalDistance) <=
            qAbs(verticalDistance)
        ) {
            return false;
        }

        if (horizontalDistance < 0) {
            int nextPage =
                pageStack->currentIndex() + 1;

            if (nextPage < pageStack->count()) {
                pageStack->setCurrentIndex(nextPage);
            }
        }
        else {
            int previousPage =
                pageStack->currentIndex() - 1;

            if (previousPage >= 0) {
                pageStack->setCurrentIndex(previousPage);
            }
        }

        return true;
    }

    return QWidget::eventFilter(watched, event);
}