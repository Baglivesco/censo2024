cmake_minimum_required(VERSION 3.20)
project(censo2024 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Incluir directorio de headers
include_directories(include)

# Fuentes
set(SOURCES
    src/main.cpp
    src/censo.cpp
)

add_executable(censo2024 ${SOURCES})

# Copiar datos al directorio de build para que las rutas relativas funcionen
file(COPY data DESTINATION ${CMAKE_BINARY_DIR})
