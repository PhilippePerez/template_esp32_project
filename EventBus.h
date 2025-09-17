#ifndef PHIL_EVENT_BUS_H
#define PHIL_EVENT_BUS_H

#include <Arduino.h>
#include <vector>
#include <algorithm>
#include <memory>
#include <functional>
#include <ArduinoLog.h>
#include <optional>

#include "Scheduler.h"

template<typename EventType>
class Event {
    unsigned long timestamp_;
    EventType type_;
    int priority_;

public:
    unsigned long id_;

    explicit Event(const EventType &type, const int priority = 0, const unsigned long timestamp = millis())
        : type_(type), priority_(priority), timestamp_(timestamp), id_(0) {
    }

    virtual ~Event() = default;

    EventType type() const { return type_; }
    int priority() const { return priority_; }
    unsigned long timestamp() const { return timestamp_; }
    unsigned long id() const { return id_; }
};

template<typename EventType>
class EventQueue final {
    std::vector<std::unique_ptr<Event<EventType> > > events;
    unsigned long unique_id_ = 0;

    void add_event(std::unique_ptr<Event<EventType> > event) {
        event->id_ = unique_id_++;
        events.push_back(std::move(event));

        std::sort(events.begin(), events.end(),
                  [](const std::unique_ptr<Event<EventType> > &a, const std::unique_ptr<Event<EventType> > &b) {
                      if (a->priority() != b->priority())
                          return a->priority() > b->priority();
                      return a->timestamp() < b->timestamp();
                  });
    }

public:
    EventQueue() = default;

    unsigned long push(const Event<EventType> &event) {
        auto ptr = std::make_unique<Event<EventType> >(event);
        unsigned long id = unique_id_;
        add_event(std::move(ptr));
        return id;
    }

    std::unique_ptr<Event<EventType> > pop() {
        if (events.empty()) {
            return nullptr;
        }
        auto first = std::move(events.front());
        events.erase(events.begin());
        return first;
    }

    void remove(unsigned long eventId) {
        events.erase(
            std::remove_if(events.begin(), events.end(),
                           [eventId](const std::unique_ptr<Event<EventType> > &e) { return e->id_ == eventId; }),
            events.end()
        );
    }

    bool empty() const { return events.empty(); }
};

template<typename EventType>
class EventListener final {
    std::function<void(const Event<EventType> &)> callback;
    std::optional<std::function<bool(const Event<EventType> &)> > filter_;

public:
    EventListener(const std::function<void(const Event<EventType> &)> &callback,
                  const std::optional<std::function<bool(const Event<EventType> &)> > &filter = std::nullopt)
        : callback(callback), filter_(filter) {
    }

    bool accepts(const Event<EventType> &event) const {
        return !filter_.has_value() || (*filter_)(event);
    }

    void handle(const Event<EventType> &event) const {
        return callback(event);
    }
};

template<typename EventType>
class EventBus final {
    EventQueue<EventType> events_;
    std::vector<EventListener<EventType> > listeners;

public:
    EventBus() = default;

    unsigned long fire(const Event<EventType> &event) {
        return events_.push(event);
    }

    void subscribe(const std::function<void(const Event<EventType> &)> &callback,
                   const std::optional<EventType> &type = std::nullopt) {
        auto filter = [type](auto &event) {
            return !type.has_value() || event.type() == type;
        };
        listeners.emplace_back(EventListener<EventType>(callback, filter));
    }

    void dispatch() {
        while (auto event = events_.pop()) {
            if (event == nullptr) {
                break;
            }

            for (auto &listener: listeners) {
                if (!listener.accepts(*event)) {
                    continue;
                }
                try {
                    listener.handle(*event);
                } catch (std::exception &e) {
                    if (e.what()) {
                        Log.error("Event bus listener error:%s\n",e.what());
                    } else {
                        Log.error("Event bus listener error.\n");
                    }
                }
            }
        }
    }

    bool idle() const {
        return events_.empty();
    }
};

#endif // PHIL_EVENT_BUS_H
