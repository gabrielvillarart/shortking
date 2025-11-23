#include "log.hpp"

log_message::log_message(log_level level, const std::string &message)
: message(message), level(level)
{
    print();
}

void log_message::print() const
{
    using enum log_level;

    switch (level)
    {
    case debug:
        std::println("debug: {}", message);
        break;
    case info:
        std::println("info: {}", message);
        break;
    case warning:
        std::println("warning: {}", message);
        break;
    case error:
        std::println("error: {}", message);
        break;
    case fatal:
        std::println("fatal: {}", message);
        break;
    }
}
