#include "aggregator/alert_service.h"

#include <utility>

namespace aggregator {

AlertService::AlertService(AlertRepository& repository, EventLog& log, SeverityEngine severity)
    : repository_(repository), log_(log), severity_(std::move(severity)) {}

IngestResult AlertService::ingest(const RawAlert& raw) {
    const NormalizationResult normalized = normalizer_.normalize(raw);
    if (!normalized.ok()) {
        log_.append(EventType::Error, "Оповещение отклонено: " + normalized.error);
        IngestResult result;
        result.error = normalized.error;
        return result;
    }

    Alert alert = *normalized.alert;
    alert.severity = severity_.assign(alert);
    const UpsertResult upserted = repository_.upsert(alert);

    IngestResult result;
    result.accepted = true;
    result.duplicate = upserted.kind == UpsertKind::Updated;
    result.id = upserted.id;
    result.repeatCount = upserted.repeatCount;
    result.severity = alert.severity;
    result.criticalNotification =
        upserted.kind == UpsertKind::Created && alert.severity == Severity::Critical;

    if (result.duplicate) {
        log_.append(EventType::Info,
                    "Дубликат объединён: " + alert.sourceName + " / " + alert.type +
                        " (повторов: " + std::to_string(result.repeatCount) + ")");
    } else {
        log_.append(EventType::Info,
                    "Оповещение принято: " + alert.sourceName + " / " + alert.type);
    }
    if (result.criticalNotification) {
        log_.append(EventType::Warning, "Показано критическое уведомление: " + alert.description);
    }
    return result;
}

bool AlertService::acknowledge(const std::string& id, std::string* error) {
    if (!repository_.acknowledge(id, std::chrono::system_clock::now(), error)) {
        if (error != nullptr) {
            log_.append(EventType::Error, "Не удалось подтвердить оповещение: " + *error);
        }
        return false;
    }
    log_.append(EventType::Acknowledged, "Подтверждено оповещение id=" + id);
    return true;
}

}  // namespace aggregator
