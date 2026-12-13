cmake_minimum_required(VERSION 3.20)
project(SpotifyCPP VERSION 0.10.0 LANGUAGES CXX)

include(FetchContent)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# --- Options ---
# This allows users to build the library without examples by default
option(BUILD_EXAMPLES "Build the example applications" ON)

# --- Dependencies ---
# CURL
find_package(CURL QUIET)

if(NOT CURL_FOUND)
    message(STATUS "CURL not found locally. Fetching and building libcurl via FetchContent...")

    # Save caller's BUILD_SHARED_LIBS state and force static libcurl on Windows
    set(_PREV_BUILD_SHARED_LIBS ${BUILD_SHARED_LIBS})
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

    set(BUILD_CURL_EXE OFF CACHE BOOL "" FORCE)
    set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
    set(CURL_ENABLE_EXPORT_TARGET OFF CACHE BOOL "" FORCE)
    set(CURL_DISABLE_INSTALL ON CACHE BOOL "" FORCE)
    set(ENABLE_CURL_MANUAL OFF CACHE BOOL "" FORCE)
    set(HTTP_ONLY ON CACHE BOOL "" FORCE)
    set(CURL_USE_LIBPSL OFF CACHE BOOL "" FORCE)

    if(WIN32)
        set(CURL_USE_SCHANNEL ON CACHE BOOL "" FORCE)
    endif()

    FetchContent_Declare(
            CURL
            GIT_REPOSITORY https://github.com/curl/curl.git
            GIT_TAG        curl-8_11_1
            GIT_SHALLOW    TRUE
            EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(CURL)
endif()

find_package(Threads REQUIRED)

# --- Library ---
add_library(SpotifyCPP STATIC
        src/auth/Auth.cpp
        src/auth/AuthServer.cpp
        src/core/Client.cpp
        src/util/Http.cpp
        src/util/Tools.cpp
        src/util/JsonMapping.cpp
        src/api/AlbumAPI.cpp
        src/api/ArtistAPI.cpp
        src/api/AudiobookAPI.cpp
        src/api/BaseAPI.cpp
        src/api/BrowseAPI.cpp
        src/api/CategoryAPI.cpp
        src/api/ChapterAPI.cpp
        src/api/EpisodeAPI.cpp
        src/api/PlayerAPI.cpp
        src/api/PlaylistAPI.cpp
        src/api/ShowsAPI.cpp
        src/api/TrackAPI.cpp
        src/api/UsersAPI.cpp
        src/extensions/VisualAPI.cpp
        src/extensions/TokenStore.cpp
)

if(WIN32)
    target_compile_definitions(SpotifyCPP PUBLIC _WIN32_WINNT=0x0A00)
    target_link_libraries(SpotifyCPP PUBLIC ws2_32 crypt32)
endif()

# Public includes: SpotifyCPP
target_include_directories(SpotifyCPP PUBLIC include)

# Private include: Thirdparty
target_include_directories(SpotifyCPP PUBLIC thirdparty)


target_link_libraries(SpotifyCPP PUBLIC
        CURL::libcurl
        Threads::Threads
)

# --- Optional Examples
if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()