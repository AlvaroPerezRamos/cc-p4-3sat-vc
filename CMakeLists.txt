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
#
# Pruebas:
#   ctest --test-dir build --output-on-failure
#
# Cobertura (requiere gcovr):
#   cmake -S . -B build -DCOBERTURA=ON
#   cmake --build build && ctest --test-dir build
#   cmake --build build --target cobertura
#
# Memoria (requiere LaTeX y latexmk; ver memoria/README.md):
#   cmake --build build --target memoria      -> build/memoria/main.pdf
# =============================================================================

cmake_minimum_required(VERSION 3.16)

project(
  Reduccion3SATaVC
  VERSION 0.1.0
  DESCRIPTION "Reducción polinomial de 3SAT a Vertex Cover"
  LANGUAGES CXX
)

# -----------------------------------------------------------------------------
# Opciones
# -----------------------------------------------------------------------------
option(AVISOS_COMO_ERRORES "Trata los avisos del compilador como errores (lo usa el CI)" OFF)
option(COBERTURA "Compila con instrumentación de cobertura (gcov)" OFF)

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
# Opciones de compilación comunes
# Un target INTERFACE reúne los avisos y la cobertura, de modo que la librería,
# el ejecutable y los tests se compilan exactamente igual.
# -----------------------------------------------------------------------------
add_library(opciones_compilacion INTERFACE)

if(MSVC)
  target_compile_options(opciones_compilacion INTERFACE /W4)
  if(AVISOS_COMO_ERRORES)
    target_compile_options(opciones_compilacion INTERFACE /WX)
  endif()
else()
  target_compile_options(opciones_compilacion INTERFACE -Wall -Wextra -Wpedantic)
  if(AVISOS_COMO_ERRORES)
    target_compile_options(opciones_compilacion INTERFACE -Werror)
  endif()
endif()

if(COBERTURA)
  if(MSVC)
    message(FATAL_ERROR "La cobertura solo está disponible con GCC o Clang")
  endif()
  target_compile_options(opciones_compilacion INTERFACE --coverage -O0)
  target_link_options(opciones_compilacion INTERFACE --coverage)
endif()

# -----------------------------------------------------------------------------
# Librería con todo el código salvo main.cc
# Los tests enlazan con ella sin arrastrar la función main del programa.
# CONFIGURE_DEPENDS hace que CMake detecte los ficheros nuevos de src/ sin
# tener que modificar este fichero.
# -----------------------------------------------------------------------------
file(GLOB_RECURSE FICHEROS_FUENTE CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/*.cc")
list(REMOVE_ITEM FICHEROS_FUENTE "${PROJECT_SOURCE_DIR}/src/main.cc")

add_library(reduccion_lib STATIC ${FICHEROS_FUENTE})
target_include_directories(reduccion_lib PUBLIC "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(reduccion_lib
  PUBLIC nlohmann_json::nlohmann_json
  PRIVATE opciones_compilacion
)

# -----------------------------------------------------------------------------
# Ejecutable principal
# -----------------------------------------------------------------------------
add_executable(reduccion "${PROJECT_SOURCE_DIR}/src/main.cc")
target_link_libraries(reduccion PRIVATE reduccion_lib opciones_compilacion)

# -----------------------------------------------------------------------------
# Pruebas
# Las pruebas se definen en tests/CMakeLists.txt y se ejecutan con ctest.
# -----------------------------------------------------------------------------
enable_testing()
if(EXISTS "${PROJECT_SOURCE_DIR}/tests/CMakeLists.txt")
  add_subdirectory(tests)
endif()

# -----------------------------------------------------------------------------
# Informe de cobertura
# Objetivo "cobertura": genera el informe con gcovr tras ejecutar las pruebas.
# Solo se mide el código propio (src/ e include/), no las dependencias.
# -----------------------------------------------------------------------------
if(COBERTURA)
  find_program(RUTA_GCOVR gcovr)
  if(RUTA_GCOVR)
    add_custom_target(cobertura
      COMMAND ${CMAKE_COMMAND} -E make_directory "${PROJECT_BINARY_DIR}/cobertura"
      COMMAND ${RUTA_GCOVR}
              --root "${PROJECT_SOURCE_DIR}"
              --filter "${PROJECT_SOURCE_DIR}/src/"
              --filter "${PROJECT_SOURCE_DIR}/include/"
              --txt
              --html-details "${PROJECT_BINARY_DIR}/cobertura/index.html"
              "${PROJECT_BINARY_DIR}"
      WORKING_DIRECTORY "${PROJECT_BINARY_DIR}"
      COMMENT "Generando el informe de cobertura en build/cobertura/index.html"
    )
  else()
    message(WARNING "COBERTURA=ON pero no se encuentra gcovr (pip install gcovr)")
  endif()
endif()

# -----------------------------------------------------------------------------
# Memoria
# Objetivo "memoria": compila memoria/main.tex con latexmk (pdfLaTeX + Biber).
# No forma parte de "all": solo se ejecuta si se pide, así que no afecta al
# CI ni a quien no tenga LaTeX instalado. Si falta latexmk, no se crea.
# Los auxiliares y el PDF van a build/memoria/ para no ensuciar memoria/.
# -----------------------------------------------------------------------------
find_program(RUTA_LATEXMK latexmk)
if(RUTA_LATEXMK AND EXISTS "${PROJECT_SOURCE_DIR}/memoria/main.tex")
  add_custom_target(memoria
    COMMAND ${RUTA_LATEXMK} -pdf -interaction=nonstopmode -halt-on-error
            -outdir=${PROJECT_BINARY_DIR}/memoria main.tex
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}/memoria"
    COMMENT "Compilando la memoria en build/memoria/main.pdf"
    VERBATIM
  )
endif()