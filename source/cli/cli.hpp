#pragma once

#include "core/types.hpp"
#include "core/string_buffer.hpp"
#include "core/log.hpp"

class cli_argument 
{
    public:
    bool is_already_set = false;

    public:
    cli_argument() = delete;
    cli_argument(const cli_argument&) = delete;
    cli_argument operator=(const cli_argument&) = delete;
    
    public:
    consteval cli_argument(string_buffer<32> argument, string_buffer<255> default_value = "", string_buffer<2040> description = "")
      : argument(argument), 
        value(default_value), 
        description(description)
    {}

    bool matches(const char* string) const
    {
        return argument.matches(string);
    }

    const char* get_argument() const
    {
        return argument;
    }

    const char* get_value() const
    {
        return value;
    }

    void set_value(const char* new_value)
    {
        value = new_value;
    }

    private:
    string_buffer<32> argument;
    string_buffer<255> value;
    string_buffer<2040> description;
};

struct cli_parser
{
    // CLI DEFAULTS
    public:
    inline static cli_argument port_argument = 
        cli_argument("port", "58000", "Port number to be used by the shortener");
    
    private:
    inline static constexpr cli_argument* arguments[] = {
        &port_argument
    };

    private:
    std::expected<cli_argument*, log_message> parse_argument(char* argv);

    public:
    std::expected<bool, log_message> parse_arguments(int argc, char* argv[]);
};