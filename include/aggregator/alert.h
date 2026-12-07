#pragma once

#include <chrono>
#include <string>

namespace aggregator {

enum class SourceType {
    Service,
    Weather,
    NetworkAnomaly
};

enum class Severity {
    Info = 0,
    Warning = 1,
    Critical = 2
};

std::string toString(SourceType type);
std::string toString(Severity severity);

SourceType sourceTypeFromString(const std::string& value);
Severity severityFromString(const std::string& value);

struct RawAlert {
    SourceType sourceType = SourceType::Service;
    std::string sourceName;
    std::string type;
    std::string description;
    std::chrono::system_clock::time_point occurredAt = std::chrono::system_clock::now();
};

struct Alert {
    std::string id;
    SourceType sourceType = SourceType::Service;
    std::string sourceName;
    std::string type;
    Severity severity = Severity::Info;
    std::string description;
    std::chrono::system_clock::time_point firstSeen{};
    std::chrono::system_clock::time_point lastSeen{};
    int repeatCount = 1;
    bool acknowledged = false;
    std::chrono::system_clock::time_point acknowledgedAt{};
};

std::string formatTime(std::chrono::system_clock::time_point point);
std::string canonicalKey(const Alert& alert);

}  // namespace aggregator
