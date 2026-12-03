# =============================================================================
# Pruebas del proyecto (se ejecutan con ctest)
#
# Este fichero es el "maestro": no define pruebas, solo prepara lo común y
# carga cada grupo desde su propio fichero. Así cada integrante puede añadir
# pruebas en su fichero sin pisar los cambios de los demás.
#
#   programa/funciones.cmake     Funciones para registrar pruebas (sin pruebas)
#   programa/humo.cmake          Argumentos y ayuda
#   programa/ficheros.cmake      Rutas: inexistente, carpeta, mismo fichero, aviso...
#   programa/validas.cmake       Entradas válidas: salida igual a la esperada
#   programa/errores.cmake       Entradas inválidas: mensaje de error esperado
#   programa/equivalencia.cmake  Satisfacible <=> cobertura de tamaño <= B
#   unitarias/                   Pruebas de cada clase con GoogleTest
#
# Para ejecutar solo un grupo se usa la etiqueta (LABELS) del grupo:
#   ctest --test-dir build -L errores
#   ctest --test-dir build -L unitarias
# =============================================================================

set(DIRECTORIO_ENTRADAS "${PROJECT_SOURCE_DIR}/instancias/entradas")
set(DIRECTORIO_SALIDAS_ESPERADAS "${PROJECT_SOURCE_DIR}/instancias/salidas")

# Las salidas que generan las pruebas van a build/tests/salidas, nunca a instancias/.
set(DIRECTORIO_SALIDAS_PRUEBAS "${CMAKE_CURRENT_BINARY_DIR}/salidas")
file(MAKE_DIRECTORY "${DIRECTORIO_SALIDAS_PRUEBAS}")

# Pruebas del programa completo: ejecutan "reduccion" y comprueban lo que muestra.
include(programa/funciones.cmake)
include(programa/humo.cmake)
include(programa/ficheros.cmake)
include(programa/validas.cmake)
include(programa/errores.cmake)
include(programa/equivalencia.cmake)

# Comprueba que ninguna entrada error-*.json se ha quedado sin registrar.
comprobar_errores_registrados()

# Pruebas unitarias: cada clase por separado, enlazando con reduccion_lib.
add_subdirectory(unitarias)
