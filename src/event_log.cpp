#include "aggregator/event_log.h"

namespace aggregator {

std::string toString(EventType type) {
    switch (type) {
        case EventType::Info: return "Информация";
        case EventType::Warning: return "Предупреждение";
        case EventType::Error: return "Ошибка";
        case EventType::Acknowledged: return "Подтверждение";
    }
    return "Информация";
}

void EventLog::append(EventType type, std::string message) {
    entries_.push_back({std::chrono::system_clock::now(), type, std::move(message)});
}

}  // namespace aggregator
