# =============================================================================
# Pruebas de ficheros: rutas de entrada y salida (docs/formato.md, apartado 2).
# =============================================================================

add_test(NAME fichero_entrada_inexistente
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/no_existe.json"
                           "${DIRECTORIO_SALIDAS_PRUEBAS}/no_existe.json")
set_tests_properties(fichero_entrada_inexistente PROPERTIES
                     PASS_REGULAR_EXPRESSION "no existe"
                     LABELS ficheros)

add_test(NAME fichero_entrada_carpeta
         COMMAND reduccion "${PROJECT_SOURCE_DIR}/include"
                           "${DIRECTORIO_SALIDAS_PRUEBAS}/carpeta.json")
set_tests_properties(fichero_entrada_carpeta PROPERTIES
                     PASS_REGULAR_EXPRESSION "no es un fichero regular"
                     LABELS ficheros)

# La misma ruta escrita de dos formas distintas sigue siendo el mismo fichero.
add_test(NAME fichero_mismo_fichero
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/ejemplo-correcto.json"
                           "${DIRECTORIO_ENTRADAS}/./ejemplo-correcto.json")
set_tests_properties(fichero_mismo_fichero PROPERTIES
                     PASS_REGULAR_EXPRESSION "mismo fichero"
                     LABELS ficheros)

add_test(NAME fichero_salida_carpeta_inexistente
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/ejemplo-correcto.json"
                           "${DIRECTORIO_SALIDAS_PRUEBAS}/carpeta_inexistente/salida.json")
set_tests_properties(fichero_salida_carpeta_inexistente PROPERTIES
                     PASS_REGULAR_EXPRESSION "No se puede crear el fichero de salida"
                     LABELS ficheros)

add_test(NAME fichero_salida_es_carpeta
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/ejemplo-correcto.json"
                           "${DIRECTORIO_SALIDAS_PRUEBAS}")
set_tests_properties(fichero_salida_es_carpeta PROPERTIES
                     PASS_REGULAR_EXPRESSION "es una carpeta, no un fichero"
                     LABELS ficheros)

# Si la salida ya existe se sobrescribe y se avisa. Reutiliza el fichero que
# genera validas.cmake para ejemplo-correcto (fixture "generada_..."), y se
# ejecuta después de compararlo para no cambiarlo mientras se compara.
add_test(NAME fichero_aviso_sobrescritura
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/ejemplo-correcto.json"
                           "${DIRECTORIO_SALIDAS_PRUEBAS}/ejemplo-correcto.json")
set_tests_properties(fichero_aviso_sobrescritura PROPERTIES
                     FIXTURES_REQUIRED generada_ejemplo-correcto
                     DEPENDS comparar_ejemplo-correcto
                     PASS_REGULAR_EXPRESSION "Aviso: .* ya existía y se ha sobrescrito"
                     LABELS ficheros)
