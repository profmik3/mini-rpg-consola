cmake_minimum_required(VERSION 3.16)
project(mazmorra CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(mazmorra
    src/main.cpp
    src/Utiles.cpp
    src/Item.cpp
    src/Inventario.cpp
    src/Personaje.cpp
    src/Heroe.cpp
    src/Enemigo.cpp
    src/Juego.cpp
)

# Deja el ejecutable en la raiz del proyecto para que encuentre la carpeta data/
set_target_properties(mazmorra PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
)
