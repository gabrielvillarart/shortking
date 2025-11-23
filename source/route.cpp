#include "route.hpp"

crow::response route::get_number(const crow::request &request)
{
    if (request.body.size() != sizeof(int64)) {
        return crow::response(400, "Invalid payload size");
    }

    int64 value;
    std::memcpy(&value, request.body.data(), sizeof(value));

    value = be64toh(value);

    return crow::response{std::format("Received number: {}", value)};
}