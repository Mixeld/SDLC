#include <chrono>
#include <iostream>
#include <string>
#include <vector>

#include "aggregator/alert_repository.h"
#include "aggregator/alert_service.h"
#include "aggregator/event_log.h"
#include "aggregator/normalizer.h"
#include "aggregator/severity_engine.h"
#include "aggregator/source_adapter.h"
#include "aggregator/source_health_monitor.h"

using namespace aggregator;
using namespace std::chrono_literals;

namespace {

int failures = 0;
int checks = 0;

void check(bool condition, const std::string& message) {
    ++checks;
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << "\n";
    }
}

RawAlert alert(const std::string& description = "Сервис не ответил за 10 с") {
    RawAlert raw;
    raw.sourceName = "Сервис API";
    raw.sourceType = SourceType::Service;
    raw.type = "Недоступность сервиса";
    raw.description = description;
    raw.occurredAt = std::chrono::system_clock::now();
    return raw;
}

void testNormalization() {
    Normalizer normalizer;
    RawAlert raw = alert();
    raw.description.clear();
    auto result = normalizer.normalize(raw);
    check(!result.ok(), "пустое описание должно отклоняться");
    check(!result.error.empty(), "ошибка нормализации должна содержать причину");

    raw = alert();
    result = normalizer.normalize(raw);
    check(result.ok(), "корректное оповещение должно нормализоваться");
    check(result.alert->sourceName == "Сервис API", "имя источника должно сохраняться");
}

void testDeduplication() {
    AlertRepository repository;
    EventLog log;
    AlertService service(repository, log);
    for (int i = 0; i < 10; ++i) {
        const auto result = service.ingest(alert());
        check(result.accepted, "оповещение должно приниматься");
        check(result.repeatCount == i + 1, "счётчик повторений должен расти");
    }
    check(repository.size() == 1, "10 повторов должны давать одну запись");
    check(repository.all().front().repeatCount == 10, "счётчик должен быть равен 10");
}

void testSeverity() {
    SeverityEngine engine;
    Alert critical;
    critical.type = "Недоступность сервиса";
    critical.description = "Сервис не ответил за 10 с";
    check(engine.assign(critical) == Severity::Critical, "недоступность — критический уровень");

    Alert warning;
    warning.type = "Сетевая аномалия";
    warning.description = "Потеря пакетов";
    check(engine.assign(warning) == Severity::Warning, "аномалия — предупреждение");

    Alert info;
    info.type = "Погодное предупреждение";
    info.description = "Ожидается ветер";
    check(engine.assign(info) == Severity::Info, "погода — информационный уровень");

    Alert unknown;
    unknown.type = "Прочее";
    unknown.description = "Нейтральное событие";
    check(engine.assign(unknown) == Severity::Info, "по умолчанию — информационный уровень");
}

void testAcknowledge() {
    AlertRepository repository;
    EventLog log;
    AlertService service(repository, log);
    service.ingest(alert());
    const std::string id = repository.all().front().id;
    check(repository.activeCount() == 1, "до подтверждения запись активна");
    std::string error;
    check(service.acknowledge(id, &error), "подтверждение должно выполняться");
    check(repository.activeCount() == 0, "после подтверждения запись неактивна");
    check(repository.visible(true).empty(), "подтверждённая запись скрывается фильтром");
    check(!service.acknowledge(id, &error), "повторное подтверждение должно отклоняться");
}

void testTimeoutIsolation() {
    SourceHealthMonitor monitor;
    FunctionSourceAdapter bad("bad", [](std::chrono::milliseconds) {
        return FetchResult::failure("Узел не ответил за 10 с");
    });
    FunctionSourceAdapter good("good", [](std::chrono::milliseconds) {
        return FetchResult::success(alert());
    });

    const auto badResult = monitor.poll(bad, 10ms);
    const auto goodResult = monitor.poll(good, 10ms);
    check(badResult.status == SourceStatus::Unavailable, "сбойный источник должен быть недоступен");
    check(goodResult.status == SourceStatus::Available,
          "остальные источники должны оставаться доступными");
    check(!badResult.error.empty(), "причина недоступности должна сохраняться");
}

void testSorting() {
    AlertRepository repository;
    EventLog log;
    AlertService service(repository, log);

    RawAlert info = alert("Ожидается ветер");
    info.sourceName = "Погода";
    info.sourceType = SourceType::Weather;
    info.type = "Погодное предупреждение";
    service.ingest(info);
    service.ingest(alert());

    const auto visible = repository.visible(false);
    check(visible.size() == 2, "в списке должно быть две записи");
    check(visible.front().severity == Severity::Critical,
          "критическое оповещение должно быть выше");
}

}  // namespace

int main() {
    testNormalization();
    testDeduplication();
    testSeverity();
    testAcknowledge();
    testTimeoutIsolation();
    testSorting();

    std::cout << "Проверок выполнено: " << checks << ", ошибок: " << failures << "\n";
    if (failures == 0) {
        std::cout << "Все тесты пройдены\n";
        return 0;
    }
    return 1;
}
