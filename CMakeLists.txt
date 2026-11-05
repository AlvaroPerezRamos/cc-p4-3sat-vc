# =============================================================================
# Práctica 4 - Complejidad Computacional (Grupo 3)
# Reducción polinomial: 3SAT -> Vertex Cover
# Universidad de La Laguna - Curso 2026/27
#
# Compilación (desde la raíz del repositorio):
#   cmake -S . -B build
#   cmake --build build
#
# Ejecución:
#   ./build/reduccion <entrada_3sat.json> <salida_vc.json>
# =============================================================================

cmake_minimum_required(VERSION 3.16)

project(
  Reduccion3SATaVC
  VERSION 0.1.0
  DESCRIPTION "Reducción polinomial de 3SAT a Vertex Cover"
  LANGUAGES CXX
)

# -----------------------------------------------------------------------------
# Estándar de C++
# Se exige C++17 de forma obligatoria y sin extensiones propias del compilador,
# para que el código se comporte igual en g++, clang y MSVC.
# -----------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -----------------------------------------------------------------------------
# Tipo de compilación por defecto
# Si no se indica, se compila en modo Debug (símbolos de depuración, sin
# optimizar). Para la versión final: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
# -----------------------------------------------------------------------------
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Tipo de compilación" FORCE)
endif()

# Genera compile_commands.json para que los editores (VS Code, CLion...)
# resuelvan correctamente las cabeceras y el autocompletado.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# -----------------------------------------------------------------------------
# Dependencias externas
# nlohmann/json se descarga automáticamente al configurar el proyecto.
# La versión está fijada para que todos los integrantes usen exactamente la misma.
# -----------------------------------------------------------------------------
include(FetchContent)

# Evita el aviso de CMake >= 3.24 sobre las marcas de tiempo de las descargas.
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()

FetchContent_Declare(
  json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)

# -----------------------------------------------------------------------------
# Ejecutable principal
# Se compilan automáticamente todos los .cc de src/. CONFIGURE_DEPENDS hace que
# CMake detecte los archivos nuevos sin tener que modificar este fichero.
# -----------------------------------------------------------------------------
file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/*.cc")

add_executable(reduccion ${SOURCE_FILES})

target_include_directories(reduccion PRIVATE "${PROJECT_SOURCE_DIR}/include")

target_link_libraries(reduccion PRIVATE nlohmann_json::nlohmann_json)

# -----------------------------------------------------------------------------
# Avisos del compilador
# Se activan los avisos más habituales para detectar errores cuanto antes.
# -----------------------------------------------------------------------------
if(MSVC)
  target_compile_options(reduccion PRIVATE /W4)
else()
  target_compile_options(reduccion PRIVATE -Wall -Wextra -Wpedantic)
endif()

# -----------------------------------------------------------------------------
# Pruebas (pendiente)
# Cuando el rol F defina las pruebas en tests/, se añadirán aquí con
# enable_testing() y add_subdirectory(tests).
# -----------------------------------------------------------------------------
