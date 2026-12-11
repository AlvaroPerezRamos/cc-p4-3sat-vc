# =============================================================================
# Entradas inválidas (instancias/entradas/error-*.json): cada una debe producir
# el mensaje indicado. Si se crea un error-*.json y no se registra aquí, CMake
# se detiene al configurar (ver comprobar_errores_registrados).
#
# Agrupadas por la regla de docs/formato.md que incumplen.
# =============================================================================

# --- JSON (ErrorJsonMalFormado) ----------------------------------------------
registrar_test_error(error-fichero-vacio "JSON mal formado")
registrar_test_error(error-json-mal-formado "JSON mal formado")
registrar_test_error(error-raiz-no-objeto "La raíz del JSON debe ser un objeto")
registrar_test_error(error-clave-repetida "Clave repetida")
registrar_test_error(error-clave-repetida-anidada "Clave repetida")

# --- Campos (ErrorCampo) -----------------------------------------------------
registrar_test_error(error-falta-campo "Falta el campo obligatorio \"clausulas\"")
registrar_test_error(error-falta-variables "Falta el campo obligatorio \"variables\"")
registrar_test_error(error-problema-incorrecto "El campo \"problema\" debe ser \"3SAT\"")
registrar_test_error(error-problema-minusculas "El campo \"problema\" debe ser \"3SAT\"")
registrar_test_error(error-variables-no-lista "\"variables\" debe ser una lista no vacía")
registrar_test_error(error-variables-lista-vacia "\"variables\" debe ser una lista no vacía")
registrar_test_error(error-clausulas-no-lista "\"clausulas\" debe ser una lista")

# --- Variables (ErrorVariable) -----------------------------------------------
registrar_test_error(error-variable-no-cadena "Variable 1: debe ser una cadena")
registrar_test_error(error-variable-vacia "el nombre no puede estar vacío")
registrar_test_error(error-variable-guion "no puede empezar por '-'")
registrar_test_error(error-variable-espacios "no puede contener espacios")
registrar_test_error(error-variable-tabulador "no puede contener espacios")
registrar_test_error(error-variable-duplicada "nombre duplicado")

# --- Cláusulas y literales (ErrorClausula) -----------------------------------
registrar_test_error(error-sin-clausulas "Debe haber al menos 1 cláusula")
registrar_test_error(error-clausula-no-lista "Cláusula 1: debe ser una lista")
registrar_test_error(error-dos-literales "Cláusula 0: se esperaban 3 literales y hay 2")
registrar_test_error(error-clausula-cuatro-literales "se esperaban 3 literales y hay 4")
registrar_test_error(error-literal-no-cadena "los literales deben ser cadenas")
registrar_test_error(error-literal-vacio "literal vacío")
registrar_test_error(error-literal-solo-guion "literal vacío \"-\"")
registrar_test_error(error-literal-doble-negacion "variable no declarada en el literal \"--x1\"")
registrar_test_error(error-variable-no-declarada "variable no declarada")

add_test(
  NAME error_no_crea_salida
  COMMAND ${CMAKE_COMMAND}
    "-DPROGRAMA=$<TARGET_FILE:reduccion>"
    "-DENTRADA=${DIRECTORIO_ENTRADAS}/error-fichero-vacio.json"
    "-DSALIDA=${DIRECTORIO_SALIDAS_PRUEBAS}/error-no-crea-salida.json"
    -P "${CMAKE_CURRENT_LIST_DIR}/verificar_error_sin_salida.cmake"
)
set_tests_properties(error_no_crea_salida PROPERTIES LABELS errores)
