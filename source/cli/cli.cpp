#include "cli.hpp"

std::expected<cli_argument *, log_message> cli_parser::parse_argument(char *argv)
{
    for (cli_argument* argument_ptr : arguments)
    {
        if (!argument_ptr->matches(argv)) continue;

        return argument_ptr;
    }
    return std::unexpected(log_message(log_level::error, 
        std::format("unknown argument \"{}\".", argv)));
}

std::expected<bool, log_message> cli_parser::parse_arguments(int argc, char *argv[])
{
    for (int i = 0; i < argc; i++)
    {
        if (argv[i][0] != '-') {
            return std::unexpected(log_message(log_level::error, std::format(
                "arguments must begin with '-' character, try \"-{}\" instead.", argv[i])));
        }

        char* argument_string = argv[i] + 1;

        auto parse_result = parse_argument(argument_string);

        if (!parse_result) {
            return std::unexpected(parse_result.error());
        } 

        cli_argument& argument = *parse_result.value();

        if (argument.is_already_set) {
            return std::unexpected(log_message(log_level::error, 
                std::format("invalid redefinition of argument. argument \"{}\" already set to \"{}\".", 
                    argument.get_argument(), argument.get_value())));
        }

        i++;

        if (i >= argc) {
            return std::unexpected(log_message(log_level::error, 
                std::format("no value found for the \"{}\" argument.", argument.get_argument())));
        }
        
        argument.set_value(argv[i]);
        argument.is_already_set = true;
    }
    return true;
}