#include "aggregator/alert.h"

#include <ctime>
#include <iomanip>
#include <sstream>

namespace aggregator {

std::string toString(SourceType type) {
    switch (type) {
        case SourceType::Service: return "Сервис";
        case SourceType::Weather: return "Погода";
        case SourceType::NetworkAnomaly: return "Сетевая аномалия";
    }
    return "Неизвестно";
}

std::string toString(Severity severity) {
    switch (severity) {
        case Severity::Info: return "Информационный";
        case Severity::Warning: return "Предупреждение";
        case Severity::Critical: return "Критический";
    }
    return "Информационный";
}

SourceType sourceTypeFromString(const std::string& value) {
    if (value == "Погода" || value == "Weather" || value == "weather") {
        return SourceType::Weather;
    }
    if (value == "Сетевая аномалия" || value == "NetworkAnomaly" || value == "network") {
        return SourceType::NetworkAnomaly;
    }
    return SourceType::Service;
}

Severity severityFromString(const std::string& value) {
    if (value == "Критический" || value == "Critical" || value == "critical") {
        return Severity::Critical;
    }
    if (value == "Предупреждение" || value == "Warning" || value == "warning") {
        return Severity::Warning;
    }
    return Severity::Info;
}

std::string formatTime(std::chrono::system_clock::time_point point) {
    const std::time_t raw = std::chrono::system_clock::to_time_t(point);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &raw);
#else
    localtime_r(&raw, &local);
#endif
    std::ostringstream out;
    out << std::put_time(&local, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

std::string canonicalKey(const Alert& alert) {
    return toString(alert.sourceType) + "|" + alert.sourceName + "|" + alert.type + "|" +
           alert.description;
}

}  // namespace aggregator
