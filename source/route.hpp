#pragma once

#include "crow.h"

#include "core/types.hpp"

class route
{
    public:
    static crow::response get_number(const crow::request& request);
};