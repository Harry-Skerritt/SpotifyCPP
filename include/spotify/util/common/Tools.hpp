//
// Created by Harry Skerritt on 20/12/2025.
//

#ifndef TOOLS_H
#define TOOLS_H

#pragma once

#include <string>
#include <fstream>
#include <chrono>

namespace Spotify::Tools {

    /// @breif Locates a .env within the project
    /// @param filename The filename to search for
    /// @param start_dir Where to start searching for it
    std::string findEnv(const std::string& filename = ".env",
        const std::filesystem::path& start_dir = std::filesystem::current_path());

    /// @brief Loads a .env file to be accessed within code
    /// @param filename The path to the .env file
    void loadEnv(const std::string& filename = ".env");

    /// @brief Finds and loads the .env file to be used in the code
    inline void findAndLoadEnv() { loadEnv(findEnv()); }

    /// @brief Checks is the input string is a valid ISO 3166 Country Code
    /// @param market A string containing a country code
    /// @return True if the code is one of the 185 accepted codes
    bool isValidMarket(const std::string& market);

    /// @brief Creates an ISO 8601 formatted timestamp
    /// Example: 2023-01-15T14:30:00Z
    std::string getISOTimestamp();

    /// @brief Formats milliseconds into a "M:SS" string.
    /// Example: 185000ms -> "3:05"
    /// @param ms Time in milliseconds
    std::string formatMs(long long ms);




}



#endif //TOOLS_H
