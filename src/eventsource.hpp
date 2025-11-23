#pragma once

#include <queue>

#include "event.hpp"

// Отдельный источник событий / слушатель ввода
class EventSource {
public:
    EventSource() = default;

    // Кладем событие во внутреннюю очередь; в реальном приложении
    // это делал бы поток ОС/ввода или платформенные хуки.
    void push_event(const Event &ev) {
        queue_.push(ev);
    }

    // Неблокирующий опрос: вернуть следующее событие или Event::None сразу;
    // типичный цикл GUI с опустошением очереди каждый кадр.
    Event poll_event() {
        if (queue_.empty()) {
             return Event{Event::None};
        }
        Event ev = queue_.front();
        queue_.pop();
        return ev;
    }

private:
    std::queue<Event> queue_;
};

static EventSource s_eventsource;
