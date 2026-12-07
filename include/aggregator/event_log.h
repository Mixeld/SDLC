#pragma once

#include <chrono>
#include <string>
#include <vector>

namespace aggregator {

enum class EventType {
    Info,
    Warning,
    Error,
    Acknowledged
};

std::string toString(EventType type);

struct Event {
    std::chrono::system_clock::time_point at;
    EventType type = EventType::Info;
    std::string message;
};

class EventLog {
public:
    void append(EventType type, std::string message);
    const std::vector<Event>& entries() const { return entries_; }
    std::size_t size() const { return entries_.size(); }

private:
    std::vector<Event> entries_;
};

}  // namespace aggregator
