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

function(registrar_test_limite nombre_fichero)
  set(ruta_salida "${CMAKE_CURRENT_BINARY_DIR}/salida_${nombre_fichero}.json")
  add_test(NAME "limpiar_${nombre_fichero}"
           COMMAND ${CMAKE_COMMAND} -E remove -f "${ruta_salida}")
  set_tests_properties("limpiar_${nombre_fichero}" PROPERTIES
                       FIXTURES_SETUP "limpia_${nombre_fichero}")

  add_test(NAME "generar_${nombre_fichero}"
           COMMAND reduccion "${DIRECTORIO_ENTRADAS}/${nombre_fichero}.json"
                             "${ruta_salida}")
  set_tests_properties("generar_${nombre_fichero}" PROPERTIES
                       FIXTURES_REQUIRED "limpia_${nombre_fichero}"
                       FIXTURES_SETUP "generada_${nombre_fichero}")

  add_test(NAME "comparar_${nombre_fichero}"
           COMMAND ${CMAKE_COMMAND} -E compare_files --ignore-eol
                   "${ruta_salida}"
                   "${PROJECT_SOURCE_DIR}/instancias/salidas/${nombre_fichero}.json")
  set_tests_properties("comparar_${nombre_fichero}" PROPERTIES
                       FIXTURES_REQUIRED "generada_${nombre_fichero}")
endfunction()

registrar_test_limite(limite-literales-repetidos)
registrar_test_limite(limite-literales-complementarios)
registrar_test_limite(limite-variable-sin-usar)
registrar_test_limite(limite-campos-extra)

function(registrar_test_error nombre_fichero expresion_esperada)
  add_test(NAME "${nombre_fichero}"
           COMMAND reduccion "${DIRECTORIO_ENTRADAS}/${nombre_fichero}.json"
                             "${CMAKE_CURRENT_BINARY_DIR}/salida_${nombre_fichero}.json")
  set_tests_properties("${nombre_fichero}" PROPERTIES
                       PASS_REGULAR_EXPRESSION "${expresion_esperada}")
endfunction()

registrar_test_error(error-json-mal-formado "JSON mal formado")
registrar_test_error(error-raiz-no-objeto "La raíz del JSON debe ser un objeto")
registrar_test_error(error-clave-repetida "Clave repetida")
registrar_test_error(error-falta-campo "Falta el campo obligatorio \"clausulas\"")
registrar_test_error(error-problema-incorrecto "El campo \"problema\" debe ser \"3SAT\"")
registrar_test_error(error-variable-vacia "el nombre no puede estar vacío")
registrar_test_error(error-variable-guion "no puede empezar por '-'")
registrar_test_error(error-variable-espacios "no puede contener espacios")
registrar_test_error(error-variable-duplicada "nombre duplicado")
registrar_test_error(error-sin-clausulas "Debe haber al menos 1 cláusula")
registrar_test_error(error-clausula-cuatro-literales "se esperaban 3 literales y hay 4")
registrar_test_error(error-literal-vacio "literal vacío")
registrar_test_error(error-variable-no-declarada "variable no declarada")

add_test(NAME error_salida_carpeta_inexistente
         COMMAND reduccion "${DIRECTORIO_ENTRADAS}/ejemplo-correcto.json"
                           "${CMAKE_CURRENT_BINARY_DIR}/carpeta_inexistente/salida.json")
set_tests_properties(error_salida_carpeta_inexistente PROPERTIES
                     PASS_REGULAR_EXPRESSION "No se puede crear el fichero de salida")

find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_test(NAME equivalencia_aleatoria
         COMMAND ${Python3_EXECUTABLE}
                 "${PROJECT_SOURCE_DIR}/herramientas/comprobar_equivalencia.py"
                 $<TARGET_FILE:reduccion>)
