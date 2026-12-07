#pragma once

#include <chrono>
#include <optional>
#include <string>

#include "aggregator/alert.h"
#include "aggregator/source_adapter.h"

namespace aggregator {

enum class SourceStatus {
    Available,
    Unavailable
};

struct PollOutcome {
    SourceStatus status = SourceStatus::Unavailable;
    std::optional<RawAlert> alert;
    std::string error;
    std::chrono::milliseconds elapsed{0};
};

class SourceHealthMonitor {
public:
    PollOutcome poll(SourceAdapter& adapter, std::chrono::milliseconds timeout) const;
};

}  // namespace aggregator
