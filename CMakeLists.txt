cmake_minimum_required(VERSION 3.25)
project(scrapper VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt6 requires MOC to process Q_OBJECT headers
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# ── Qt6 ────────────────────────────────────────────────────────────────────
# Picked up via vcpkg (qtbase in vcpkg.json) OR via CMAKE_PREFIX_PATH
# if Qt was installed with the official Qt installer, e.g.:
#   cmake -DCMAKE_PREFIX_PATH="C:/Qt/6.7.3/msvc2022_64" ...
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# ── libcurl (via vcpkg) ────────────────────────────────────────────────────
find_package(CURL REQUIRED)
find_package(ZLIB REQUIRED)

# ── nlohmann/json (via vcpkg) — used by the TopDoctors mode to parse JSON-LD ─
find_package(nlohmann_json CONFIG REQUIRED)

# ── Sources ────────────────────────────────────────────────────────────────
add_executable(scrapper WIN32
    src/main.cpp
    src/csv_reader.cpp
    src/xlsx_reader.cpp
    src/clutch_scraper.cpp
    src/general_scraper.cpp
    src/topdoctors_scraper.h
    src/topdoctors_scraper.cpp
    src/output_writer.cpp
    src/scraper_thread.h
    src/scraper_thread.cpp
    src/main_window.h
    src/main_window.cpp
)

target_include_directories(scrapper PRIVATE src)

target_link_libraries(scrapper PRIVATE
    CURL::libcurl
    ZLIB::ZLIB
    nlohmann_json::nlohmann_json
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

if(MSVC)
    target_compile_definitions(scrapper PRIVATE
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
        WIN32_LEAN_AND_MEAN
    )
    # /wd4127 /wd4251: Qt6 header noise
    target_compile_options(scrapper PRIVATE /W4 /utf-8 /wd4127 /wd4251)
endif()
