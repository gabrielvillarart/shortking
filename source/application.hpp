#pragma once

#include "crow.h"

#include "core/types.hpp"

class shortking_application
{
    public:
    shortking_application() = default;
    shortking_application(const shortking_application&) = delete;
    shortking_application& operator=(const shortking_application&) = delete;

    public:
    int parse_cli_arguments(int cli_arguments_count, char** cli_arguments);
    int setup_web_application();
    int run_web_application();
    
    private:
    int cli_arguments_count;
    char** cli_arguments;
    uint16 port;
    crow::SimpleApp web_application;
};