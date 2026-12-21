#include "PhysicalHomeButton.h"

#include <QDebug>
#include <QDateTime>

namespace
{
    constexpr unsigned int HOME_GPIO = 5; //physical pi pin 29
    constexpr qint64 DEBOUNCE_TIME_MS = 200; //means two presses occurring within 200 ms are treated as 1
    constexpr qint64 LONG_PRESS_THRESHOLD_MS = 1500; //long press = 1.5 seconds
}

PhysicalHomeButton::PhysicalHomeButton(QObject* parent)
    : QObject(parent)
{
    //open gpio controller
    chip = gpiod_chip_open("/dev/gpiochip0");

    if (!chip) {
        qWarning() << "Could not open /dev/gpiochip0";
        return;
    }

    gpiod_line_settings* settings = gpiod_line_settings_new();

    if (!settings) {
        qWarning() << "Could not create GPIO settings";
        gpiod_chip_close(chip);
        chip = nullptr;
        return;
    }

    gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_INPUT);

    // Watch for both button press and button release transitions.
    gpiod_line_settings_set_edge_detection(settings, GPIOD_LINE_EDGE_BOTH);

    gpiod_line_settings_set_bias(settings, GPIOD_LINE_BIAS_PULL_UP);

    gpiod_line_config* lineConfig = gpiod_line_config_new();

    if (!lineConfig) {
        qWarning() << "Could not create GPIO line config";
        gpiod_line_settings_free(settings);
        gpiod_chip_close(chip);
        chip = nullptr;
        return;
    }

    int result = gpiod_line_config_add_line_settings(
        lineConfig,
        &HOME_GPIO,
        1,
        settings
    );

    gpiod_line_settings_free(settings);

    if (result < 0) {
        qWarning() << "Could not configure GPIO5";
        gpiod_line_config_free(lineConfig);
        gpiod_chip_close(chip);
        chip = nullptr;
        return;
    }

    gpiod_request_config* requestConfig = gpiod_request_config_new();

    if (!requestConfig) {
        qWarning() << "Could not create GPIO request config";
        gpiod_line_config_free(lineConfig);
        gpiod_chip_close(chip);
        chip = nullptr;
        return;
    }

    gpiod_request_config_set_consumer(requestConfig, "AquariumLS-HomeButton");

    request = gpiod_chip_request_lines(
        chip,
        requestConfig,
        lineConfig
    );

    gpiod_request_config_free(requestConfig);
    gpiod_line_config_free(lineConfig);

    if (!request) {
        qWarning() << "Could not request GPIO5";
        gpiod_chip_close(chip);
        chip = nullptr;
        return;
    }

    int gpioFileDescriptor =
        gpiod_line_request_get_fd(request);

    if (gpioFileDescriptor < 0) {
        qWarning() << "Could not get GPIO event file descriptor";
        gpiod_line_request_release(request);
        request = nullptr;
        gpiod_chip_close(chip);
        chip = nullptr;
        return;
    }

    notifier = new QSocketNotifier(
        gpioFileDescriptor,
        QSocketNotifier::Read,
        this
    );

    connect(
        notifier,
        &QSocketNotifier::activated,
        this,
        [this](auto)
        {
            handleGpioEvent();
        }
    );

    qDebug() << "Physical Home button listening on BCM GPIO5";
}

PhysicalHomeButton::~PhysicalHomeButton()
{
    if (notifier) {
        notifier->setEnabled(false);
    }

    if (request) {
        gpiod_line_request_release(request);
        request = nullptr;
    }

    if (chip) {
        gpiod_chip_close(chip);
        chip = nullptr;
    }
}

void PhysicalHomeButton::handleGpioEvent()
{
    if (!request) {
        return;
    }

    gpiod_edge_event_buffer* buffer =
        gpiod_edge_event_buffer_new(4);

    if (!buffer) {
        qWarning() << "Could not create GPIO event buffer";
        return;
    }

    int eventCount = gpiod_line_request_read_edge_events(
            request,
            buffer,
            4
        );

    if (eventCount < 0) {
        qWarning() << "Could not read GPIO event";
        gpiod_edge_event_buffer_free(buffer);
        return;
    }

    for (int i = 0; i < eventCount; ++i) {
        gpiod_edge_event* event =
            gpiod_edge_event_buffer_get_event(buffer, i);

        if (!event) {
            continue;
        }

        auto eventType = gpiod_edge_event_get_event_type(event);

        qint64 currentTime = QDateTime::currentMSecsSinceEpoch();

        if (eventType == GPIOD_EDGE_EVENT_FALLING_EDGE) {
            // The button was pressed.

            if (
                currentTime - lastPressTime
                < DEBOUNCE_TIME_MS
            ) {
                continue;
            }

            lastPressTime = currentTime;
            pressStartTime = currentTime;
        }
        else if (eventType == GPIOD_EDGE_EVENT_RISING_EDGE) {
            // The button was released.

            if (pressStartTime == 0) {
                continue;
            }

            qint64 heldDuration =
                currentTime - pressStartTime;

            qDebug() << "Button held for" << heldDuration << "ms";

            if (heldDuration >= LONG_PRESS_THRESHOLD_MS) {
                emit longPressed();
            }
            else {
                emit shortPressed();
            }

            pressStartTime = 0;
        }
    }

    gpiod_edge_event_buffer_free(buffer);
}