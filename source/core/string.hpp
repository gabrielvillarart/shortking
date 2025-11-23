#pragma once

#include <string>

#include "core/convert.hpp"

template<>
std::expected<uint16, log_message> convert<std::string, uint16>(const std::string& in_string)
{
    uint64 value;
    try
    {
        value = std::stoull(in_string);
    }
    catch(const std::exception& e)
    {
        return std::unexpected(log_message(log_level::error,
            std::format("can't convert \"{}\" into a valid uint16.", in_string)));
    }

    if (value > (uint64)(uint16(~0))) {
        return std::unexpected(log_message(log_level::error,
            std::format("value {} clamped into {} during string to uint16 conversion.", value, (uint16)value)));
    }

    return (uint16)value;
}