#ifndef PHIL_SENSOR_H
#define PHIL_SENSOR_H

#include <Arduino.h>
#include <ArduinoLog.h>

class BooleanSensor {
    int pin_ = 21;
    bool motion_ = false;
    bool alarm_ = false;
    unsigned long frozen_since = -1;
    unsigned long freeze_ms;
    std::string name_;
    bool freeze_switch = true;

public:
    explicit BooleanSensor(const int pin = 21, const unsigned long freeze_sec = 10,
                           const std::string &name = "Anonymous") {
        pin_ = pin;
        freeze_ms = freeze_sec * 1000;
        name_ = name;
    }

    void init() {
        pinMode(pin_, INPUT);
    }

    int pin() const {
        return pin_;
    }

    void update() {
        auto now = millis();
        if (frozen_since != -1) {
            if (now - frozen_since < freeze_ms) {
                if (freeze_switch) {
                    if (Log.getLevel() == LOG_LEVEL_VERBOSE) {
                        Log.verbose("Sensor %s frozen.\n", name_.c_str());
                    }
                    freeze_switch = false;
                }
                return;
            }
            frozen_since = -1;
            freeze_switch = true;
        }

        if (freeze_switch) {
            if (Log.getLevel() == LOG_LEVEL_VERBOSE) {
                Log.verbose("Sensor %s updated.\n", name_.c_str());
            }
            freeze_switch = false;
        }

        alarm_ = digitalRead(pin_) > 0;
        if (alarm_) {
            frozen_since = now;
            freeze_switch = true;
        }
    }

    /**
     * This will return true only once per time window.
     * @return true if pir has detected something over the detection window
     */
    bool alarm() {
        bool result = alarm_;
        alarm_ = false;
        return result;
    }
};


#endif // PHIL_SENSOR_H
