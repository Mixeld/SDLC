#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "aggregator/alert_service.h"
#include "aggregator/event_log.h"
#include "aggregator/source_adapter.h"
#include "aggregator/source_health_monitor.h"

using namespace aggregator;
using namespace std::chrono_literals;

namespace {

RawAlert makeAlert(const std::string& source,
                   SourceType type,
                   const std::string& alertType,
                   const std::string& description) {
    RawAlert alert;
    alert.sourceName = source;
    alert.sourceType = type;
    alert.type = alertType;
    alert.description = description;
    alert.occurredAt = std::chrono::system_clock::now();
    return alert;
}

void printList(const AlertRepository& repository) {
    std::cout << "\nЕдиный список оповещений\n";
    std::cout << std::string(96, '-') << "\n";
    std::cout << std::left << std::setw(18) << "Источник" << std::setw(22) << "Тип"
              << std::setw(17) << "Критичность" << std::setw(6) << "Повт."
              << "Подтверждено\n";
    std::cout << std::string(96, '-') << "\n";
    for (const auto& alert : repository.visible(false)) {
        std::cout << std::left << std::setw(18) << alert.sourceName << std::setw(22) << alert.type
                  << std::setw(17) << toString(alert.severity) << std::setw(6) << alert.repeatCount
                  << (alert.acknowledged ? "да" : "нет") << "\n";
    }
    std::cout << std::string(96, '-') << "\n";
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    AlertRepository repository;
    EventLog log;
    AlertService service(repository, log);
    SourceHealthMonitor monitor;

    FunctionSourceAdapter serviceAdapter(
        "Сервис API", [](std::chrono::milliseconds) {
            return FetchResult::success(makeAlert("Сервис API", SourceType::Service,
                                                  "Недоступность сервиса",
                                                  "Сервис не ответил за 10 с"));
        });
    FunctionSourceAdapter weatherAdapter(
        "Погода", [](std::chrono::milliseconds) {
            return FetchResult::success(makeAlert("Погода", SourceType::Weather,
                                                  "Погодное предупреждение",
                                                  "Ожидается сильный ветер"));
        });
    FunctionSourceAdapter anomalyAdapter(
        "Сетевые аномалии", [](std::chrono::milliseconds) {
            return FetchResult::failure("Узел не ответил за 10 с");
        });

    std::cout << "Демонстрация основного функционала агрегатора\n";
    std::cout << "1. Опрос источников с таймаутом 10 с\n";

    PollOutcome servicePoll = monitor.poll(serviceAdapter, 10s);
    for (int repeat = 0; repeat < 10 && servicePoll.status == SourceStatus::Available; ++repeat) {
        service.ingest(*servicePoll.alert);
    }
    std::cout << "   Сервис API: " << (servicePoll.status == SourceStatus::Available
                                          ? "доступен"
                                          : "недоступен")
              << ", оповещений обработано: 10\n";

    PollOutcome weatherPoll = monitor.poll(weatherAdapter, 10s);
    if (weatherPoll.status == SourceStatus::Available) {
        service.ingest(*weatherPoll.alert);
    }

    PollOutcome anomalyPoll = monitor.poll(anomalyAdapter, 10s);
    log.append(EventType::Error,
               "Источник «Сетевые аномалии»: " + anomalyPoll.error +
                   " (остальные источники продолжают работу)");

    std::cout << "   Сетевые аномалии: "
              << (anomalyPoll.status == SourceStatus::Unavailable ? "недоступен" : "доступен")
              << " — сбой изолирован\n";

    printList(repository);

    const auto alerts = repository.all();
    if (!alerts.empty()) {
        std::string error;
        service.acknowledge(alerts.front().id, &error);
        std::cout << "\nПодтверждено оповещение id=" << alerts.front().id << "\n";
    }

    printList(repository);

    std::cout << "\nЖурнал событий (" << log.size() << " записей):\n";
    for (const auto& event : log.entries()) {
        std::cout << "  [" << toString(event.type) << "] " << formatTime(event.at) << " — "
                  << event.message << "\n";
    }

    std::cout << "\nИтог: активных записей — " << repository.activeCount()
              << ", всего записей — " << repository.size() << "\n";
    return 0;
}
