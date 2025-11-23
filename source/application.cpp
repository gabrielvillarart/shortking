#include "application.hpp"

#include <iostream>
#include <stdexcept>
#include <print>

#include "cli/cli.hpp"
#include "route.hpp"
#include "core/string.hpp"

int shortking_application::parse_cli_arguments(int cli_arguments_count, char **cli_arguments)
{
    cli_parser cli;

    if (cli_arguments_count > 1)
    {
        auto cli_parsing_result = cli.parse_arguments(cli_arguments_count - 1, cli_arguments + 1);

        if (!cli_parsing_result) {
            log_message(log_level::fatal, "failed to parse arguments.\n"
                "  use \"shortking -help\" to list all the valid arguments.\n"
                "  quitting application.");
            return 1;
        }
    }

    auto port_conversion_result = convert<std::string, uint16>(cli.port_argument.get_value());

    if (!port_conversion_result) {
        log_message(log_level::fatal, "invalid \"-port\" argument value, please specify an valid integer number between 1024 and 65535.");
        return 1;
    }

    port = port_conversion_result.value();

    if (port < 1024) {
        log_message(log_level::fatal, 
            std::format("port set to \"{}\", out of valid range. "
            "please specify an valid integer number between 1024 and 65535.", port));
        return 1;
    }

    return 0;
}

int shortking_application::setup_web_application()
{
    CROW_ROUTE(web_application, "/v1/get/").methods(crow::HTTPMethod::Post)(&route::get_number);

    return 0;
}

int shortking_application::run_web_application()
{
    try
    {
        web_application.port(port).multithreaded().run();
        // web_application.port(port).ssl_file("server.crt", "server.key").multithreaded().run();
    }
    catch (const asio::system_error& ec)
    {
        return ec.code().value();
    }

    return 0;
}
