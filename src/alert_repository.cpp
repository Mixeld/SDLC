#include "aggregator/alert_repository.h"

#include <algorithm>

namespace aggregator {

UpsertResult AlertRepository::upsert(Alert alert) {
    const std::string key = canonicalKey(alert);
    const auto it = activeIndex_.find(key);
    if (it != activeIndex_.end()) {
        Alert& existing = alerts_[it->second];
        existing.lastSeen = alert.lastSeen;
        existing.repeatCount += 1;
        if (static_cast<int>(alert.severity) > static_cast<int>(existing.severity)) {
            existing.severity = alert.severity;
        }
        return {UpsertKind::Updated, existing.id, existing.repeatCount};
    }

    const std::size_t index = alerts_.size();
    alerts_.push_back(std::move(alert));
    activeIndex_[key] = index;
    return {UpsertKind::Created, alerts_.back().id, alerts_.back().repeatCount};
}

std::optional<Alert> AlertRepository::findById(const std::string& id) const {
    for (const auto& alert : alerts_) {
        if (alert.id == id) {
            return alert;
        }
    }
    return std::nullopt;
}

bool AlertRepository::acknowledge(const std::string& id,
                                  std::chrono::system_clock::time_point at,
                                  std::string* error) {
    for (auto& alert : alerts_) {
        if (alert.id != id) {
            continue;
        }
        if (alert.acknowledged) {
            if (error != nullptr) {
                *error = "Оповещение уже подтверждено";
            }
            return false;
        }
        alert.acknowledged = true;
        alert.acknowledgedAt = at;
        activeIndex_.erase(canonicalKey(alert));
        return true;
    }
    if (error != nullptr) {
        *error = "Оповещение не найдено";
    }
    return false;
}

std::vector<Alert> AlertRepository::all() const {
    return alerts_;
}

std::vector<Alert> AlertRepository::visible(bool hideAcknowledged) const {
    std::vector<Alert> result;
    for (const auto& alert : alerts_) {
        if (!hideAcknowledged || !alert.acknowledged) {
            result.push_back(alert);
        }
    }
    return sortAlerts(std::move(result));
}

std::vector<Alert> sortAlerts(std::vector<Alert> alerts) {
    std::sort(alerts.begin(), alerts.end(), [](const Alert& left, const Alert& right) {
        if (left.severity != right.severity) {
            return static_cast<int>(left.severity) > static_cast<int>(right.severity);
        }
        return left.lastSeen > right.lastSeen;
    });
    return alerts;
}

}  // namespace aggregator
