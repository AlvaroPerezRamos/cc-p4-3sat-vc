# =============================================================================
# Equivalencia de la reducción: la fórmula es satisfacible si y solo si el
# grafo generado tiene una cobertura de tamaño <= B. Lo comprueba por fuerza
# bruta herramientas/comprobar_equivalencia.py.
# =============================================================================

find_package(Python3 COMPONENTS Interpreter REQUIRED)
set(SCRIPT_EQUIVALENCIA "${PROJECT_SOURCE_DIR}/herramientas/comprobar_equivalencia.py")

# Fórmulas aleatorias pequeñas (semilla fija: el resultado es reproducible).
# Se generan en una carpeta temporal; el script no escribe en instancias/.
add_test(NAME equivalencia_aleatoria
         COMMAND ${Python3_EXECUTABLE} "${SCRIPT_EQUIVALENCIA}" $<TARGET_FILE:reduccion>)
set_tests_properties(equivalencia_aleatoria PROPERTIES LABELS equivalencia)

# Todas las entradas válidas del repositorio (las mismas que valida validas.cmake).
file(GLOB ficheros_salida_esperada CONFIGURE_DEPENDS "${DIRECTORIO_SALIDAS_ESPERADAS}/*.json")
set(ficheros_entrada_valida "")
foreach(ruta_salida_esperada IN LISTS ficheros_salida_esperada)
  get_filename_component(nombre_fichero "${ruta_salida_esperada}" NAME)
  list(APPEND ficheros_entrada_valida "${DIRECTORIO_ENTRADAS}/${nombre_fichero}")
endforeach()

add_test(NAME equivalencia_instancias
         COMMAND ${Python3_EXECUTABLE} "${SCRIPT_EQUIVALENCIA}" $<TARGET_FILE:reduccion>
                 --instancias ${ficheros_entrada_valida})
set_tests_properties(equivalencia_instancias PROPERTIES LABELS equivalencia)
