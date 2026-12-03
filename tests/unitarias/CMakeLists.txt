# =============================================================================
# Pruebas unitarias con GoogleTest.
#
# Cada fichero test_*.cc prueba una clase y es un ejecutable propio. Se
# registran AUTOMÁTICAMENTE: para añadir uno basta con crear el fichero; no
# hay que tocar este CMakeLists.txt.
#
# gtest_discover_tests registra en CTest cada TEST() por separado, con el
# nombre <Grupo>.<Prueba>, así que se pueden lanzar sueltos:
#   ctest --test-dir build -R LectorFormula
# =============================================================================

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/releases/download/v1.15.2/googletest-1.15.2.tar.gz
)
# En Windows, usa la misma biblioteca de ejecución que el resto del proyecto.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
# Solo se necesita GoogleTest, no GoogleMock ni instalar nada.
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

file(GLOB ficheros_test CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/test_*.cc")

foreach(ruta_test IN LISTS ficheros_test)
  get_filename_component(nombre_test "${ruta_test}" NAME_WE)
  add_executable(${nombre_test} "${ruta_test}")
  target_link_libraries(${nombre_test} PRIVATE reduccion_lib opciones_compilacion GTest::gtest_main)
  # Las pruebas que leen ficheros los buscan a partir de esta ruta.
  target_compile_definitions(${nombre_test} PRIVATE
                             DIRECTORIO_ENTRADAS="${DIRECTORIO_ENTRADAS}"
                             DIRECTORIO_SALIDAS_PRUEBAS="${DIRECTORIO_SALIDAS_PRUEBAS}")
  gtest_discover_tests(${nombre_test} PROPERTIES LABELS unitarias)
endforeach()
