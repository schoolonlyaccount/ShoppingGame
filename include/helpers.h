// helpers.h
#pragma once

// C++ standard library imports
#include <iostream>
#include <string>
#include <cstddef>
#include <cstdlib>

/**
 * @brief Writes a value to standard output.
 *
 * @tparam T The type of the value to print.
 * @param value The value to write.
 * @param newLine Whether to append a newline character (default: true).
 * @param flush Whether to flush the output buffer (default: false).
 */
template <typename T>
void print(const T &value, const bool newLine = true, const bool flush = false)
{
    std::cout << value;

    if (newLine)
    {
        std::cout.put('\n');
    }

    if (flush)
    {
        std::cout.flush();
    }
}

/**
 * @brief Removes leading and trailing whitespaces from a string.
 *
 * @param str The input string to trim.
 * @return A new string with leading and trailing whitespace removed.
 */
inline std::string trim(const std::string &str)
{
    const std::string whitespace = " \t\n\r\f\v";

    const std::size_t first = str.find_first_not_of(whitespace);
    if (first == std::string::npos)
    {
        return ""; // String is empty or contains only whitespace
    }

    const std::size_t last = str.find_last_not_of(whitespace);
    return str.substr(first, last - first + 1);
}

/**
 * @brief Writes a message to standard output and gets a line of input.
 *
 * @param prompt The message to write.
 * @param newLine Whether to append a newline character (default: true).
 * @param flush Whether to flush the output buffer (default: false).
 * @return The input string.
 */
inline std::string get_input(const std::string &prompt, const bool newLine = false, const bool flush = true)
{
    std::string input;

    std::cout << prompt;

    if (newLine)
    {
        std::cout.put('\n');
    }

    if (flush)
    {
        std::cout.flush();
    }

    std::getline(std::cin, input);

    return trim(input);
}

/**
 * @brief Clears the console screen for the correct platform.
 */
inline void clear_console()
{
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}