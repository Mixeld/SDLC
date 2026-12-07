#include "aggregator/source_health_monitor.h"

#include <exception>

namespace aggregator {

PollOutcome SourceHealthMonitor::poll(SourceAdapter& adapter,
                                      std::chrono::milliseconds timeout) const {
    const auto started = std::chrono::steady_clock::now();
    FetchResult result;
    try {
        result = adapter.fetch(timeout);
    } catch (const std::exception& ex) {
        result = FetchResult::failure(ex.what());
    } catch (...) {
        result = FetchResult::failure("Неизвестная ошибка адаптера");
    }

    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - started);

    if (elapsed > timeout) {
        return {SourceStatus::Unavailable, std::nullopt,
                "Превышен таймаут ожидания источника", elapsed};
    }
    if (!result.ok) {
        return {SourceStatus::Unavailable, std::nullopt,
                result.error.empty() ? "Источник вернул ошибку" : result.error, elapsed};
    }
    if (!result.alert.has_value()) {
        return {SourceStatus::Unavailable, std::nullopt,
                "Источник не вернул оповещение", elapsed};
    }
    return {SourceStatus::Available, result.alert, {}, elapsed};
}

}  // namespace aggregator
