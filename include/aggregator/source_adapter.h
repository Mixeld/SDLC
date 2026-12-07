#pragma once

#include <chrono>
#include <functional>
#include <optional>
#include <string>

#include "aggregator/alert.h"

namespace aggregator {

struct FetchResult {
    bool ok = false;
    std::optional<RawAlert> alert;
    std::string error;

    static FetchResult success(RawAlert alert);
    static FetchResult failure(std::string error);
};

class SourceAdapter {
public:
    virtual ~SourceAdapter() = default;
    virtual std::string name() const = 0;
    virtual FetchResult fetch(std::chrono::milliseconds timeout) = 0;
};

class FunctionSourceAdapter final : public SourceAdapter {
public:
    using Handler = std::function<FetchResult(std::chrono::milliseconds)>;

    FunctionSourceAdapter(std::string name, Handler handler);

    std::string name() const override;
    FetchResult fetch(std::chrono::milliseconds timeout) override;

private:
    std::string name_;
    Handler handler_;
};

}  // namespace aggregator
