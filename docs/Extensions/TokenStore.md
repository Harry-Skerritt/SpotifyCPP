# TokenStore

## What Is It?

The TokenStore is an abstract class which must be implemented by the end user.

It takes the form of:
```c++
    class TokenStore {
    public:
        virtual ~TokenStore() = default;
        virtual void save(const AuthResponse& auth) = 0;
        virtual std::optional<AuthResponse> load() = 0;
    };
```

It allows for the storage of `AuthResponses` which allow for re-authentication without opening the browser.

**This is fully optional**

## How To Implement It

To implement your own `TokenStore` simply make a class that extends `public TokenStore`,
as seen below.

```c++
    class FileTokenStore : public TokenStore {
    public:
        explicit FileTokenStore(std::filesystem::path cache_path = ".spotify_token_cache");
        void save(const AuthResponse& auth) override;
        std::optional<AuthResponse> load() override;

    private:
        std::filesystem::path m_cache_path;
    };
```

## FileTokenStore

The library provides a `FileTokenStore` class which can be used for some uses cases / testing.

This stores the values in a file called `.spotify_token_cache`.

The `TokenStore` is implemented within the `Auth` class to be automatically used if present.

