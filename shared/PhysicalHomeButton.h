#pragma once

#include <QObject>
#include <QSocketNotifier>

#include <gpiod.h>

class PhysicalHomeButton: public QObject
{
    Q_OBJECT

    public:
        explicit PhysicalHomeButton(QObject* parent = nullptr);
        ~PhysicalHomeButton();

    signals:
        // void pressed();

        void shortPressed();
        void longPressed();

    private:
        void handleGpioEvent();
        //chip represents pi controller
        gpiod_chip* chip = nullptr;
        //request represents our requests to use GPIO5
        gpiod_line_request* request = nullptr;
        //notifier connects the Linux GPIO event file descriptor to QT
        QSocketNotifier* notifier = nullptr;
        //buttons can be pressed multiple times in a row so duplicate pressed will be ignored
        qint64 lastPressTime = 0;
        //time variable remembers when the current button hold began
        qint64 pressStartTime = 0;
};