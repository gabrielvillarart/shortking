#pragma once

#include <string>
#include <print>
#include <expected>

#include "core/types.hpp"

enum class log_level : uint8
{
    debug,
    info,
    warning,
    error,
    fatal
};

class log_message
{
    public:
    log_message(log_level level, const std::string& message);
    
    void print() const;

    private:
    const std::string message;
    const log_level level;
};