cmake_minimum_required(VERSION 3.20)

project(LilithRat LANGUAGES CXX)

# ---------------------------------
# Compiler settings
# ---------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ---------------------------------
# Build types
# ---------------------------------
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------
# Compiler-specific flags
# ---------------------------------
if(MSVC)
    add_compile_options(/W3)
else()
    add_compile_options(-Wall -Wextra)
endif()

# ---------------------------------
# Define executable
# ---------------------------------
add_executable(Lilith
    Lilith/client.cpp
    Lilith/client.h
    Lilith/cmdRedirect.cpp
    Lilith/cmdRedirect.h
    Lilith/conversion.cpp
    Lilith/conversion.h
    Lilith/encryption.cpp
    Lilith/encryption.h
    Lilith/FileTransferData.h
    Lilith/general.cpp
    Lilith/general.h
    Lilith/keylogger.cpp
    Lilith/keylogger.h
    Lilith/main.cpp
    Lilith/Packet.cpp
    Lilith/Packet.h
    Lilith/PacketManager.cpp
    Lilith/PacketManager.h
    Lilith/PacketType.h
    Lilith/SendGetMethods.cpp
    Lilith/settings.cpp
    Lilith/settings.h
    Lilith/utility.cpp
    Lilith/utility.h
)

add_executable(LilithServer
    Server/FileTransferData.h
    Server/general.cpp
    Server/general.h
    Server/main.cpp
    Server/Packet.cpp
    Server/Packet.h
    Server/PacketManager.cpp
    Server/PacketManager.h
    Server/PacketStructs.cpp
    Server/PacketStructs.h
    Server/PacketType.h
    Server/SendGetMethods.cpp
    Server/server.cpp
    Server/server.h
)

# ---------------------------------
# Include directories
# ---------------------------------
target_include_directories(Lilith PRIVATE
    Lilith/
)

target_include_directories(LilithServer PRIVATE
    Server/
)

# ---------------------------------
# Windows-specific libraries (optional)
# ---------------------------------
if(WIN32)
target_link_libraries(Lilith PRIVATE ws2_32 advapi32 user32)
target_link_libraries(LilithServer PRIVATE ws2_32 advapi32 user32)
endif()