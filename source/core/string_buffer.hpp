#pragma once

#include "core/types.hpp"
#include "core/log.hpp"

template<uint64 buffer_length>
struct string_buffer {

    consteval string_buffer() = default;
    
    template<uint64 literal_length>
    consteval string_buffer(const char (&literal)[literal_length])
    {
        static_assert(literal_length <= buffer_length, "Literal used to initiallize buffer must be shorter than the buffer.");

        for (uint64 index = 0; index < literal_length; index++)
        {
            buffer[index] = literal[index];
        }
    }

    string_buffer& operator=(const char* new_value)
    {
        for (uint64 i = 0; i < buffer_length; i++)
        {
            buffer[i] = new_value[i];

            if (new_value[i] == 0)
                return *this;
        }

        buffer[buffer_length - 1] = 0;

        log_message(log_level::warning, 
            std::format("string buffer clamped by assignment overflow.\n"
            "clamped string:\n{}.", buffer));

        return *this;
    }

    operator const char*() const
    {
        return buffer;
    }

    constexpr bool matches(const char* string, bool case_sensitive = true) const
    {
        uint64 index = 0;

        if (case_sensitive)
        {
            while (index < buffer_length && string[index] != 0)
            {
                if (buffer[index] != string[index])
                    return false;

                index++;
            }
        }
        else
        {
            while (index < buffer_length && string[index] != 0)
            {
                const char buffer_char = buffer[index] >= 'A' && buffer[index] <= 'Z' ? buffer[index] ^ 0b00100000 : buffer[index];
                const char string_char = string[index] >= 'A' && string[index] <= 'Z' ? string[index] ^ 0b00100000 : string[index];
                if (buffer_char != string_char)
                    return false;
                
                index++;
            }
        }
        
        return buffer[index] == 0;
    }
    
    char buffer[buffer_length] = {};
};