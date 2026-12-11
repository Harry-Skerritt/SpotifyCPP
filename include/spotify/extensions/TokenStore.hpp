//
// Created by Harry Skerritt on 11/12/2026.
//

#ifndef TOKENSTORE_H
#define TOKENSTORE_H
#include <filesystem>
#include <optional>
#include <string>

#include "spotify/models/AuthModels.hpp"

namespace Spotify::Extensions {

    class TokenStore {
    public:
        virtual ~TokenStore() = default;
        virtual void save(const AuthResponse& auth) = 0;
        virtual std::optional<AuthResponse> load() = 0;
    };

    class FileTokenStore : public TokenStore {
    public:
        explicit FileTokenStore(std::filesystem::path cache_path = ".spotify_token_cache");
        void save(const AuthResponse& auth) override;
        std::optional<AuthResponse> load() override;

    private:
        std::filesystem::path m_cache_path;
    };

}

#endif //TOKENSTORE_H
