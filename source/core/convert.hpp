#pragma once

#include <expected>
#include "core/log.hpp"

template<typename type_in, typename type_out>
std::expected<type_out, log_message> convert(const type_in& value_in)
{
    static_assert(false, "undefined conversion.");
    return std::unexpected(log_message(log_level::fatal, "undefined conversion."));
}