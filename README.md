# SpotifyCPP

[![PlatformIO Registry](https://badges.registry.platformio.org/packages/harryskerritt/library/SpotifyCPP.svg)](https://registry.platformio.org/libraries/harryskerritt/SpotifyCPP)

A modern, high-performance **C++ library for the Spotify Web API**. Designed to be lightweight and intuitive, this library provides comprehensive access to Spotify's ecosystem—from catalog metadata to real-time player controls.

Built for developers who want a "no-nonsense" interface to Spotify without the overhead of heavy frameworks.

*This project is **not** affiliated with Spotify AB*

---

## Features

- **Full Catalog Access**: Deep integration for Albums, Tracks, Artists, Shows, and Episodes.
- **Smart Player Controls**: Real-time interaction with the Spotify Player (Transfer playback, seek, shuffle, repeat, and volume).
- **Automated Auth**: Handles the OAuth2 **Authorization Code Flow** with a built-in local server to capture redirect codes.
- **Robust Models**: Statically typed C++ objects for all API responses—no more searching through raw JSON strings.
- **Paging Support**: Simple iterator-like access for large datasets (Top Tracks, Playlists, Search results).
- **Error Handling**: Granular exception system including `APIException`, `NetworkException`, and `RateLimitException`.

---

## Current Version: v0.10.1

### v0.10.0. -> v0.10.1
- Fixed bug when using refresh token to re-authenticate

### v0.9.7 -> v0.10.0
- Added the `TokenStore` abstract class
- Added the `FileTokenStore` implementation

### v0.9.6 -> v0.9.7
- Updated Copyright date to 2026
- Added `findAndLoadEnv` function to allow easier usage of .env files

### v0.9.5 -> v0.9.6
- Updated the VisualAPI to include a vibrancy option

### v0.9.4 -> v0.9.5
- Fixed bugs

### v0.9.3 -> v0.9.4
- Added `VisualAPI` for interacting with my custom API to get the average album cover colour

### v0.9.2 -> v0.9.3
- Added a `begin` function which allows a silent login to continue sessions
- Added a `getRefreshToken` function to accompany this

### What will be in v1.0.0
- Documentation needs finalising
- Some data types need fully implementing
- Final tests

---

## Built With

- **[nlohmann/json](https://github.com/nlohmann/json)** - The "JSON for Modern C++" library. We use this for all JSON parsing and serialization. Its intuitive syntax allowed us to keep the library codebase clean and maintainable.
  - *Credit to Niels Lohmann and contributors for this incredible piece of software.*
- **[yhirose/cpp-httplib](https://github.com/yhirose/cpp-httplib)** - Used for the internal `AuthServer` to handle OAuth callbacks.
- **[libcurl](https://curl.se/libcurl/)** - Powers the underlying HTTP network layer.

---

## What you can do

### Currently Playing CLI
![Currently Playing CLI Gif](https://raw.githubusercontent.com/Harry-Skerritt/files/refs/heads/main/Jan-01-2026%2022-35-17.gif)

This example was build with the library and can be found here: [Now Playing CLI](/examples/realworld/now_playing.cpp)

It is also easy to get started with: [Getting Started](/docs/Tutorials/GettingStarted.md)

---

## Installation

### Requirements
- A C++20 compatible compiler (GCC 10+, Clang 10+, or MSVC 19.29+)
- `libcurl` installed on your system.
- `CMake` 3.15 or higher.

### Including in project

SpotifyCPP library provides the following header files that can be included in your project:

`spotify.hpp`

```c++
#include <spotify/spotify.hpp>
```

---


### Building from Source
```bash
git clone https://github.com/Harry-Skerritt/SpotifyAPILib.git
cd SpotifyAPILib
mkdir build && cd build
cmake ..
make
```

### CMake FetchContent
Include in CMakeLists.txt
```text
include(FetchContent)

FetchContent_Declare(
    SpotifyCPP
    GIT_REPOSITORY https://github.com/Harry-Skerritt/SpotifyCpp.git
    GIT_TAG v0.9.2
)

FetchContent_MakeAvailable(SpotifyCPP)

...

target_link_libraries(MyApp PRIVATE SpotifyCPP::SpotifyCPP)
```


### Platform.IO

1. Open `platformio.ini`,  a project configuration file located in the root of PlatformIO project.
2. Add the following line to the `lib_deps` option of `[env:]` section:

```bash
  harryskerritt/SpotifyCPP@^0.9.2
```

3. Build a project, PlatformIO will automatically install dependencies.

### PlatformIO Core CLI

1. Open PlatformIO Core CLI
2. Change directory (cd) to the PlatformIO project where platformio.ini is located.
3. Copy the following pio pkg install command and paste into the CLI shell, press Enter:
```bash
    pio pkg install --library "harryskerritt/SpotifyCPP@^0.9.2"
```


---


## Quick Start

A more in depth authentication example can be found [here](/docs/Tutorials/Authentication.md).

### 1. Simple Authentication

Using the built-in `AuthServer` to grab a token in seconds:

```c++
#include <spotify/spotify.hpp>

int main() {
    // 1. Setup credentials
    Spotify::Auth auth({ "YOUR_CLIENT_ID", "YOUR_CLIENT_SECRET" });

    // 2. Generate Auth URL & open browser
    auto url = auth.createAuthoriseURL("[http://127.0.0.1:8888/callback](http://127.0.0.1:8888/callback)", { 
        Spotify::Scope::UserReadPlaybackState, 
        Spotify::Scope::UserModifyPlaybackState 
    });
    Spotify::AuthServer::openBrowser(url);

    // 3. Listen for the redirect code
    std::string code = Spotify::AuthServer::waitForCode("127.0.0.1", 8888);
    auth.exchangeCode(code);

    // 4. Start making calls!
    Spotify::Client client(auth);
    auto user = client.users().getCurrentUserProfile();
    std::cout << "Logged in as: " << user.display_name << std::endl;
}
```

### 2. Fetching Data

```c++
// Get an album by ID
auto album = client.album().getAlbum("4aawyAB9vmq7uQrQ7Yp7M4");
std::cout << "Album: " << album.name << " (" << album.release_date << ")" << std::endl;

// List tracks in the album
for (const auto& track : album.tracks.items) {
    std::cout << " - " << track.track_number << ". " << track.name << std::endl;
}
```

---

## Examples & Docs
- [Full API Documentation](/docs/index.md)
- [Basic Endpoints](/examples/endpoints)
- [Now Playing Script](/examples/realworld/now_playing.cpp)
- [Getting Started](/docs/Tutorials/GettingStarted.md)

---

## License

Distributed under the MIT License. See `LICENSE` for more information.
