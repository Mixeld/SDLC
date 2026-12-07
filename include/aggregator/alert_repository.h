#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "aggregator/alert.h"

namespace aggregator {

enum class UpsertKind {
    Created,
    Updated
};

struct UpsertResult {
    UpsertKind kind = UpsertKind::Created;
    std::string id;
    int repeatCount = 1;
};

class AlertRepository {
public:
    UpsertResult upsert(Alert alert);
    std::optional<Alert> findById(const std::string& id) const;
    bool acknowledge(const std::string& id,
                     std::chrono::system_clock::time_point at,
                     std::string* error = nullptr);

    std::vector<Alert> all() const;
    std::vector<Alert> visible(bool hideAcknowledged) const;
    std::size_t size() const { return alerts_.size(); }
    std::size_t activeCount() const { return activeIndex_.size(); }

private:
    std::vector<Alert> alerts_;
    std::unordered_map<std::string, std::size_t> activeIndex_;
};

std::vector<Alert> sortAlerts(std::vector<Alert> alerts);

}  // namespace aggregator
