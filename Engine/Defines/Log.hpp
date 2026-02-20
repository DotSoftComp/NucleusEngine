/**
 * @file Log.hpp
 * @author Dorian LEXTERIAQUE (dlexteriaque@gmail.com)
 * @brief Simple helper to log data on the console.
 * @version 0.1
 * @date 2026-02-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once
#include <iostream>

namespace Nucleus
{
    enum class LogLevel { Info, Warning, Error };

    inline void Log(const std::string& msg, LogLevel level = LogLevel::Info)
    {
        switch(level)
        {
            case LogLevel::Info:    std::cout << "[INFO] " << msg << std::endl; break;
            case LogLevel::Warning: std::cout << "[WARN] " << msg << std::endl; break;
            case LogLevel::Error:   std::cerr << "[ERROR] " << msg << std::endl; break;
        }
    }
}