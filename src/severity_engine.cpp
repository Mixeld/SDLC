#include "aggregator/severity_engine.h"

#include <algorithm>
#include <cctype>

namespace aggregator {
namespace {

std::string toLower(const std::string& value) {
    std::string result;
    result.reserve(value.size());
    for (std::size_t i = 0; i < value.size();) {
        const unsigned char ch = static_cast<unsigned char>(value[i]);
        if (ch < 0x80) {
            result.push_back(static_cast<char>(std::tolower(ch)));
            ++i;
            continue;
        }
        // Кириллица в UTF-8 занимает два байта (U+0400…U+04FF).
        if ((ch == 0xD0 || ch == 0xD1) && i + 1 < value.size()) {
            unsigned int codePoint = ((ch & 0x1Fu) << 6) |
                                     (static_cast<unsigned char>(value[i + 1]) & 0x3Fu);
            if (codePoint >= 0x0410 && codePoint <= 0x042F) {
                codePoint += 0x20;
            } else if (codePoint == 0x0401) {
                codePoint = 0x0451;
            }
            result.push_back(static_cast<char>(0xC0 | (codePoint >> 6)));
            result.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
            i += 2;
            continue;
        }
        result.push_back(value[i]);
        ++i;
    }
    return result;
}

}  // namespace

bool containsCaseInsensitive(const std::string& haystack, const std::string& needle) {
    if (needle.empty()) {
        return false;
    }
    return toLower(haystack).find(toLower(needle)) != std::string::npos;
}

SeverityEngine::SeverityEngine() {
    rules_ = {
        {"недоступ", Severity::Critical},
        {"таймаут", Severity::Critical},
        {"сбой", Severity::Critical},
        {"аномал", Severity::Warning},
        {"потер", Severity::Warning},
        {"задерж", Severity::Warning},
        {"погод", Severity::Info},
    };
}

void SeverityEngine::setRules(std::vector<SeverityRule> rules) {
    rules_ = std::move(rules);
}

Severity SeverityEngine::assign(const Alert& alert) const {
    const std::string text = alert.type + " " + alert.description;
    for (const auto& rule : rules_) {
        if (containsCaseInsensitive(text, rule.keyword)) {
            return rule.severity;
        }
    }
    return Severity::Info;
}

}  // namespace aggregator
