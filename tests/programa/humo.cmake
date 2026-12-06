# =============================================================================
# Pruebas de humo: argumentos y ayuda.
# Comprueban que el programa arranca y responde antes de leer ningún fichero.
# =============================================================================

add_test(NAME humo_ayuda COMMAND reduccion --help)
set_tests_properties(humo_ayuda PROPERTIES
                     PASS_REGULAR_EXPRESSION "Uso:"
                     LABELS humo)

add_test(NAME humo_ayuda_corta COMMAND reduccion -h)
set_tests_properties(humo_ayuda_corta PROPERTIES
                     PASS_REGULAR_EXPRESSION "Uso:"
                     LABELS humo)

# La ayuda tiene prioridad aunque haya más argumentos.
add_test(NAME humo_ayuda_con_argumentos COMMAND reduccion entrada.json --help)
set_tests_properties(humo_ayuda_con_argumentos PROPERTIES
                     PASS_REGULAR_EXPRESSION "Uso:"
                     LABELS humo)

add_test(NAME humo_sin_argumentos COMMAND reduccion)
set_tests_properties(humo_sin_argumentos PROPERTIES
                     PASS_REGULAR_EXPRESSION "Se esperaban 2 argumentos"
                     LABELS humo)

add_test(NAME humo_un_argumento COMMAND reduccion entrada.json)
set_tests_properties(humo_un_argumento PROPERTIES
                     PASS_REGULAR_EXPRESSION "Se esperaban 2 argumentos"
                     LABELS humo)

add_test(NAME humo_tres_argumentos COMMAND reduccion a.json b.json c.json)
set_tests_properties(humo_tres_argumentos PROPERTIES
                     PASS_REGULAR_EXPRESSION "Se esperaban 2 argumentos"
                     LABELS humo)
