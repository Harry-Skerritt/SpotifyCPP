//
// Created by Harry Skerritt on 11/12/2026.
//

#include "spotify/extensions/TokenStore.hpp"
#include <fstream>

namespace Spotify::Extensions {

    FileTokenStore::FileTokenStore(std::filesystem::path cache_path) : m_cache_path(cache_path) { }

    void FileTokenStore::save(const AuthResponse &auth) {
        std::ofstream file(m_cache_path, std::ios::trunc);
        if (!file.is_open()) return;

        auto epoch_seconds = std::chrono::duration_cast<std::chrono::seconds>(
            auth.expire_time.time_since_epoch()
        ).count();

        file << "access_token=" << auth.access_token << "\n"
         << "token_type=" << auth.token_type << "\n"
         << "scope=" << auth.scope << "\n"
         << "expire_time=" << epoch_seconds << "\n"
         << "refresh_token=" << auth.refresh_token << "\n";
        file.close();

        std::error_code ec;
        std::filesystem::permissions(
            m_cache_path,
            std::filesystem::perms::owner_read | std::filesystem::perms::owner_write,
            std::filesystem::perm_options::replace,
            ec
        );
    }

    std::optional<AuthResponse> FileTokenStore::load() {
        std::ifstream file(m_cache_path);
        if (!file.is_open()) {
            return std::nullopt;
        }

        AuthResponse auth{};
        std::string line;

        while (std::getline(file, line)) {
            auto pos = line.find('=');
            if (pos == std::string::npos) continue;

            std::string key = line.substr(0, pos);
            std::string val = line.substr(pos + 1);

            if (key == "access_token") {
                auth.access_token = val;
            } else if (key == "token_type") {
                auth.token_type = val;
            } else if (key == "scope") {
                auth.scope = val;
            } else if (key == "expire_time") {
                long long epoch = std::stoll(val);
                auth.expire_time = std::chrono::system_clock::time_point(std::chrono::seconds(epoch));
            } else if (key == "refresh_token") {
                auth.refresh_token = val;
            }
        }

        if (auth.access_token.empty() && auth.refresh_token.empty()) {
            return std::nullopt;
        }

        return auth;
    }
}
