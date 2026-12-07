#pragma once

#include <string>

#include "aggregator/alert_repository.h"
#include "aggregator/event_log.h"
#include "aggregator/normalizer.h"
#include "aggregator/severity_engine.h"

namespace aggregator {

struct IngestResult {
    bool accepted = false;
    bool duplicate = false;
    bool criticalNotification = false;
    std::string id;
    int repeatCount = 0;
    Severity severity = Severity::Info;
    std::string error;
};

class AlertService {
public:
    AlertService(AlertRepository& repository, EventLog& log, SeverityEngine severity = {});

    IngestResult ingest(const RawAlert& raw);
    bool acknowledge(const std::string& id, std::string* error = nullptr);

    AlertRepository& repository() { return repository_; }
    const AlertRepository& repository() const { return repository_; }
    const EventLog& log() const { return log_; }

private:
    AlertRepository& repository_;
    EventLog& log_;
    Normalizer normalizer_;
    SeverityEngine severity_;
};

}  // namespace aggregator
