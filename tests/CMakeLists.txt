# =============================================================================
# Pruebas del programa (se ejecutan con ctest)
#
# Pruebas de humo: ejecutan el programa completo y comprueban su salida. No
# necesitan ningún framework y sirven de base hasta que el rol F añada las
# pruebas unitarias.
#
# Las pruebas de error comprueban el MENSAJE (PASS_REGULAR_EXPRESSION) y no
# solo que el programa falle: con WILL_FAIL, una violación de segmento también
# contaría como "fallo esperado" y la prueba pasaría sin detectar el problema.
# =============================================================================

set(DIRECTORIO_ENTRADAS "${PROJECT_SOURCE_DIR}/instancias/entradas")

add_test(NAME humo_ayuda COMMAND reduccion --help)
set_tests_properties(humo_ayuda PROPERTIES PASS_REGULAR_EXPRESSION "Uso:")

add_test(NAME humo_sin_argumentos COMMAND reduccion)
set_tests_properties(humo_sin_argumentos PROPERTIES PASS_REGULAR_EXPRESSION "Se esperaban 2 argumentos")

# -----------------------------------------------------------------------------
# Entrada correcta: la salida generada debe coincidir con la esperada.
# Se encadenan con fixtures de CTest: primero se borra la salida de una
# ejecución anterior (para no comparar un fichero antiguo), después se genera
# y por último se compara y se comprueba el aviso de sobrescritura.
# -----------------------------------------------------------------------------
set(SALIDA_EJEMPLO_CORRECTO "${CMAKE_CURRENT_BINARY_DIR}/salida_ejemplo_correcto.json")

add_test(NAME preparar_borrar_salida
         COMMAND ${CMAKE_COMMAND} -E remove -f "${SALIDA_EJEMPLO_CORRECTO}")
set_tests_properties(preparar_borrar_salida PROPERTIES FIXTURES_SETUP salida_limpia)

add_test(NAME humo_entrada_correcta
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/ejemplo-correcto.json"
                           "${SALIDA_EJEMPLO_CORRECTO}")
set_tests_properties(humo_entrada_correcta PROPERTIES
                     FIXTURES_REQUIRED salida_limpia
                     FIXTURES_SETUP salida_generada)

add_test(NAME salida_igual_a_esperada
         COMMAND ${CMAKE_COMMAND} -E compare_files --ignore-eol
                 "${SALIDA_EJEMPLO_CORRECTO}"
                 "${PROJECT_SOURCE_DIR}/instancias/salidas/ejemplo-correcto.json")
set_tests_properties(salida_igual_a_esperada PROPERTIES FIXTURES_REQUIRED salida_generada)

add_test(NAME humo_aviso_sobrescritura
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/ejemplo-correcto.json"
                           "${SALIDA_EJEMPLO_CORRECTO}")
set_tests_properties(humo_aviso_sobrescritura PROPERTIES
                     FIXTURES_REQUIRED salida_generada
                     DEPENDS salida_igual_a_esperada
                     PASS_REGULAR_EXPRESSION "Aviso: .* ya existía y se ha sobrescrito")

add_test(NAME humo_entrada_fallida
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/ejemplo-fallido.json"
                           "${CMAKE_CURRENT_BINARY_DIR}/salida_ejemplo_fallido.json")
set_tests_properties(humo_entrada_fallida PROPERTIES
                     PASS_REGULAR_EXPRESSION "Cláusula 0: se esperaban 3 literales")

add_test(NAME humo_entrada_inexistente
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/no_existe.json"
                           "${CMAKE_CURRENT_BINARY_DIR}/salida_no_existe.json")
set_tests_properties(humo_entrada_inexistente PROPERTIES PASS_REGULAR_EXPRESSION "no existe")

add_test(NAME humo_entrada_carpeta
         COMMAND reduccion "${PROJECT_SOURCE_DIR}/include"
                           "${CMAKE_CURRENT_BINARY_DIR}/salida_carpeta.json")
set_tests_properties(humo_entrada_carpeta PROPERTIES
                     PASS_REGULAR_EXPRESSION "no es un fichero regular")

add_test(NAME humo_mismo_fichero
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/ejemplo-correcto.json"
                           "${DIRECTORIO_ENTRADAS}/./ejemplo-correcto.json")
set_tests_properties(humo_mismo_fichero PROPERTIES PASS_REGULAR_EXPRESSION "mismo fichero")