cmake_minimum_required(VERSION 3.10)

project(file_encryptor VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenSSL REQUIRED)

qt_standard_project_setup()

set(SOURCES
    src/main.cpp
    src/Encryptor.cpp
    src/CryptoContext.cpp
    src/FileManager.cpp
    src/MainWindow.cpp
)

qt_add_executable(file_encryptor ${SOURCES})

target_include_directories(file_encryptor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(file_encryptor PRIVATE
    Qt6::Widgets
    OpenSSL::SSL
    OpenSSL::Crypto
)

add_subdirectory(tests)
