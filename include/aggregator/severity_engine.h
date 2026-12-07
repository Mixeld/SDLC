#pragma once

#include <string>
#include <vector>

#include "aggregator/alert.h"

namespace aggregator {

struct SeverityRule {
    std::string keyword;
    Severity severity = Severity::Info;
};

class SeverityEngine {
public:
    SeverityEngine();

    void setRules(std::vector<SeverityRule> rules);
    Severity assign(const Alert& alert) const;

private:
    std::vector<SeverityRule> rules_;
};

bool containsCaseInsensitive(const std::string& haystack, const std::string& needle);

}  // namespace aggregator
