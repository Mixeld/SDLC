#include "aggregator/normalizer.h"

#include <atomic>
#include <chrono>

namespace aggregator {
namespace {

std::atomic<long long> nextId{1};

bool isBlank(const std::string& value) {
    return value.find_first_not_of(" \t\r\n") == std::string::npos;
}

}  // namespace

NormalizationResult Normalizer::normalize(const RawAlert& raw) const {
    if (isBlank(raw.sourceName)) {
        return {std::nullopt, "Не заполнено имя источника"};
    }
    if (isBlank(raw.type)) {
        return {std::nullopt, "Не заполнен тип оповещения"};
    }
    if (isBlank(raw.description)) {
        return {std::nullopt, "Не заполнено описание оповещения"};
    }

    Alert alert;
    alert.id = std::to_string(nextId.fetch_add(1));
    alert.sourceType = raw.sourceType;
    alert.sourceName = raw.sourceName;
    alert.type = raw.type;
    alert.description = raw.description;
    alert.firstSeen = raw.occurredAt;
    alert.lastSeen = raw.occurredAt;
    alert.repeatCount = 1;
    alert.acknowledged = false;
    return {alert, {}};
}

}  // namespace aggregator
