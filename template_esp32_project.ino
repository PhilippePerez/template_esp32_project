#include "Arduino.h"
#include <optional>
#include "Scheduler.h"
#include "Sensor.h"
#include <ArduinoLog.h>
#include "EventBus.h"

auto eventBus = EventBus<std::string>();
BooleanSensor pirSensor;
Scheduler scheduler;

void setup() {
    Serial.begin(115200);
    Log.begin(LOG_LEVEL_VERBOSE, &Serial);
    pirSensor.init();

    if (Log.getLevel() == LOG_LEVEL_INFO) {
        Log.info("Giving time for devices to wake up ...\n");
    }
    delay(2000);

    const auto detect_heat_func = [](unsigned long alarm) {
        pirSensor.update();
        if (pirSensor.alarm()) {
            Serial.println("Alarm");
            eventBus.fire(Event<std::string>("alarm_on"));
            eventBus.fire(Event<std::string>("alarm_off"));
        }
    };
    scheduler.add(Task(detect_heat_func, 1000, -1));

    const auto watch_alarm_on = [](const Event<std::string> &event) {
        Serial.println("[Alarm]");
    };
    eventBus.subscribe(watch_alarm_on,"alarm_on");
}

void loop() {
    const auto until_next_alarm = scheduler.dispatch();
    if (eventBus.idle() && until_next_alarm != -1) {
        delay(until_next_alarm);
    }
    eventBus.dispatch();
}
