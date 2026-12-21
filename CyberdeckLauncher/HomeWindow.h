#include "../shared/PhysicalHomeButton.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QProcess>
#include <QStackedWidget>
#include <QGridLayout>
#include <QPoint>
#include <QMouseEvent>
#include <QEvent>

class HomeWindow: public QWidget{
    public:
        HomeWindow(QWidget* parent = nullptr);

    private:
        QStackedWidget* pageStack;
        QGridLayout* gridApps1;
        QGridLayout* gridApps2;
        QVBoxLayout* mainLayout;

        QWidget* page1;
        QWidget* page2;

        QProcess* notesProcess;
        QProcess* terminalProcess;
        QProcess* systemProcess;
 
        QPoint swipeStart; //where the mouse first touched
        bool trackingSwipe; //whether a swipe is currently in progress

        PhysicalHomeButton* physicalButton = nullptr;

        void enablePhysicalHomeButton();
        void disablePhysicalHomeButton();

        void openNotesApp();
        void openTerminalApp();
        void openSystemApp();
        void exitHome();

    protected:
        bool eventFilter(QObject* watched, QEvent* event) override;
};