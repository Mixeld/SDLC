# Лабораторная работа №6 — диаграммы классов, компонентов и развёртывания

Проект: **Liquid Ping** — приложение для мониторинга сетевых узлов (ICMP/TCP/ARP, OUI, статусы узлов, MVVM).

## Состав диаграмм

| № | Файл | Назначение |
|---|------|------------|
| 1 | `uml/01-models-checks-monitoring.puml` | модели, проверки и мониторинг |
| 2 | `uml/02-port-scanning-host-discovery.puml` | сканирование портов и обнаружение хостов |
| 3 | `uml/03-storage-aux-services.puml` | хранение данных и вспомогательные сервисы |
| 4 | `uml/04-presentation-mvvm.puml` | слой представления (MVVM) |
| 5 | `uml/05-shell-services.puml` | сервисы оболочки |
| 6 | `uml/06-overview-classes.puml` | обзорная диаграмма классов |
| 7 | `uml/07-components.puml` | диаграмма компонентов |
| 8 | `uml/08-deployment.puml` | диаграмма развёртывания |

Для каждой диаграммы рядом с `.puml` лежит отрендеренный `.png`.

## Отчёт

`report/Лабораторная работа 6 Лебедь М.В..docx` и `.pdf`.

## Пересборка

```powershell
java -DPLANTUML_LIMIT_SIZE=8192 -jar plantuml.jar -tpng -charset UTF-8 uml/*.puml
```
