#ifndef PHIL_SCHEDULER_H
#define PHIL_SCHEDULER_H

#include <Arduino.h>
#include <vector>
#include <algorithm>
#include <functional>
#include <ArduinoLog.h>

using std::vector;

struct Task final {
    unsigned long delay;
    unsigned long alarm;
    int repeat;
    int id;

    std::function<void(unsigned long)> run;

    explicit Task(const std::function<void(unsigned long)> &run, const unsigned long delay,
                  const int repeat = 0): delay(delay), alarm(-1), repeat(repeat), id(0), run(run) {
    };
};

class Scheduler final {
    std::vector<Task> tasks;
    int unique_id = 0;

    void add_task(const int id, Task &task) {
        task.id = id;
        task.alarm = millis() + task.delay;
        tasks.push_back(task);
        std::sort(tasks.begin(), tasks.end(), [](const Task &a, const Task &b) {
            return a.alarm < b.alarm;
        });
    }

public:
    Scheduler() = default;

    unsigned int add(Task task) {
        add_task(unique_id++, task);
        return task.id;
    }

    void remove(const unsigned int taskId) {
        tasks.erase(
            std::remove_if(tasks.begin(), tasks.end(),
                           [taskId](const Task &t) { return t.id == taskId; }),
            tasks.end()
        );
    }

    long dispatch() {
        auto now = millis();
        std::vector<Task> executed_tasks;

        std::copy_if(tasks.begin(), tasks.end(), std::back_inserter(executed_tasks), [now](Task &t) {
            return t.alarm != -1 && t.alarm <= now;
        });

        for (Task &t: executed_tasks) {
            try {
                if (Log.getLevel() == LOG_LEVEL_VERBOSE) {
                    Log.verbose("Scheduler task %d running\n", t.id);
                }
                t.run(now);
            } catch (std::exception &e) {
                if (e.what()) {
                    Log.error("Scheduler task %d error:%s\n", t.id, e.what());
                } else {
                    Log.error("Scheduler task %d error.\n", t.id);
                }
            }

            remove(t.id);
            if (t.repeat == -1) {
                add_task(t.id, t);
                continue;
            }
            if (t.repeat > 1) {
                t.repeat--;
                add_task(t.id, t);
                continue;
            }
            if (t.repeat == 1) {
                t.repeat--;
            }
        }

        if (tasks.empty()) {
            return 0;
        }
        return std::max(tasks.front().alarm - millis(), static_cast<uint32_t>(0));
    }
};

#endif // PHIL_SCHEDULER_H
