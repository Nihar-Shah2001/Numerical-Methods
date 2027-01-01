/// @file
/// Terminal and file handling shared by the programs.

#pragma once

#include "numerical/shear_stress_model.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace console
{

/// Prints a prompt and reads one value from the terminal.
/// @param prompt Text to show, without the colon.
/// @return The value.
/// @throws std::runtime_error If the input has ended or is not of the right type.
template <typename Value> Value ask(const std::string& prompt)
{
    std::cout << prompt << ": ";
    Value value{};
    if (!(std::cin >> value))
    {
        throw std::runtime_error("expected a number");
    }
    return value;
}

/// Prints a prompt and reads a positive whole number from the terminal.
/// @param prompt Text to show, without the colon.
/// @return The number.
/// @throws std::runtime_error If the input is anything else.
inline int ask_count(const std::string& prompt)
{
    const int count = ask<int>(prompt);
    if (count <= 0)
    {
        throw std::runtime_error("expected a positive number");
    }
    return count;
}

/// Opens a text file in the working directory for reading.
/// @param name File name.
/// @return The open file.
/// @throws std::runtime_error If it cannot be opened.
inline std::ifstream open_input(const std::string& name)
{
    std::ifstream file(name);
    if (!file)
    {
        throw std::runtime_error("cannot open " + name);
    }
    return file;
}

/// Writes text to a file in the working directory, replacing what was there.
/// @param name File name.
/// @param text New contents.
/// @throws std::runtime_error If it cannot be written.
inline void write_file(const std::string& name, const std::string& text)
{
    std::ofstream file(name);
    file << text;
    file.close();
    if (!file)
    {
        throw std::runtime_error("cannot write " + name);
    }
}

/// Asks for the number of data points and reads them from Data.txt.
/// @return The measurements.
/// @throws std::runtime_error If the number or the file is invalid.
inline std::vector<numerical::Measurement> ask_measurements()
{
    const int count = ask_count("Enter the number of data points");
    std::ifstream file = open_input("Data.txt");
    return numerical::read_measurements(file, count);
}

/// Asks for the bounds of every parameter of the shear-stress model.
/// @return The bounds.
/// @throws std::runtime_error If the input is not a number.
inline numerical::ParameterBounds ask_bounds()
{
    numerical::ParameterBounds bounds{};
    for (std::size_t i = 0; i < numerical::parameter_count; ++i)
    {
        const std::string name(1, numerical::parameter_names.at(i));
        bounds.at(i).lower = ask<double>("Enter the lower bound for " + name);
        bounds.at(i).upper = ask<double>("Enter the upper bound for " + name);
    }
    return bounds;
}

/// Prints the error and the parameters of a fit.
/// @param fit Fit to print.
inline void print_fit(const numerical::Fit& fit)
{
    std::cout << "\n\nTotal absolute error = " << fit.error << '\n';
    for (std::size_t i = 0; i < numerical::parameter_count; ++i)
    {
        std::cout << numerical::parameter_names.at(i) << " = " << fit.parameters.at(i) << '\n';
    }
}

/// Runs a program and reports any exception on standard error.
/// @param program Body of the program.
/// @return Exit status: 0 on success and 1 after an exception.
inline int run(void (*program)()) noexcept
{
    try
    {
        program();
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "\nError: " << error.what() << '\n';
    }
    return 1;
}

} // namespace console
