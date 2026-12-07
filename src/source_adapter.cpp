#include "aggregator/source_adapter.h"

namespace aggregator {

FetchResult FetchResult::success(RawAlert alert) {
    return {true, std::move(alert), {}};
}

FetchResult FetchResult::failure(std::string error) {
    return {false, std::nullopt, std::move(error)};
}

FunctionSourceAdapter::FunctionSourceAdapter(std::string name, Handler handler)
    : name_(std::move(name)), handler_(std::move(handler)) {}

std::string FunctionSourceAdapter::name() const {
    return name_;
}

FetchResult FunctionSourceAdapter::fetch(std::chrono::milliseconds timeout) {
    return handler_(timeout);
}

}  // namespace aggregator
