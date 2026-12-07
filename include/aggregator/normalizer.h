#pragma once

#include <optional>
#include <string>

#include "aggregator/alert.h"

namespace aggregator {

struct NormalizationResult {
    std::optional<Alert> alert;
    std::string error;

    bool ok() const { return alert.has_value(); }
};

class Normalizer {
public:
    NormalizationResult normalize(const RawAlert& raw) const;
};

}  // namespace aggregator
