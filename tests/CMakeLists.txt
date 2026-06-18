cmake_minimum_required(VERSION 3.10)

add_subdirectory(
    /opt/Catch2
    ${CMAKE_BINARY_DIR}/Catch2
)

set(CORE_SOURCES
    ../src/Encryptor.cpp
    ../src/CryptoContext.cpp
    ../src/FileManager.cpp
)

set(CORE_INCLUDES
    ${CMAKE_CURRENT_SOURCE_DIR}/../src
)

# ============================================================
# 1. Unit tests — Encryptor
# ============================================================
add_executable(test_encryptor
    test_encryptor.cpp
    ${CORE_SOURCES}
)

target_include_directories(test_encryptor PRIVATE ${CORE_INCLUDES})

target_link_libraries(test_encryptor PRIVATE
    Catch2::Catch2WithMain
    OpenSSL::SSL
    OpenSSL::Crypto
)

set_target_properties(test_encryptor PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# ============================================================
# 2. Unit tests — FileManager
# ============================================================
add_executable(test_filemanager
    test_filemanager.cpp
    ../src/FileManager.cpp
)

target_include_directories(test_filemanager PRIVATE ${CORE_INCLUDES})

target_link_libraries(test_filemanager PRIVATE
    Catch2::Catch2WithMain
)

set_target_properties(test_filemanager PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# ============================================================
# 3. Scenario 1 — encrypt/decrypt round-trip
# ============================================================
add_executable(scenario1
    scenario1.cpp
    ${CORE_SOURCES}
)

target_include_directories(scenario1 PRIVATE ${CORE_INCLUDES})

target_link_libraries(scenario1 PRIVATE
    OpenSSL::SSL
    OpenSSL::Crypto
)

set_target_properties(scenario1 PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# ============================================================
# 4. Scenario 2 — error handling
# ============================================================
add_executable(scenario2
    scenario2.cpp
    ${CORE_SOURCES}
)

target_include_directories(scenario2 PRIVATE ${CORE_INCLUDES})

target_link_libraries(scenario2 PRIVATE
    OpenSSL::SSL
    OpenSSL::Crypto
)

set_target_properties(scenario2 PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

enable_testing()
add_test(NAME unit_encryptor   COMMAND test_encryptor)
add_test(NAME unit_filemanager COMMAND test_filemanager)
add_test(NAME scenario1        COMMAND scenario1)
add_test(NAME scenario2        COMMAND scenario2)
