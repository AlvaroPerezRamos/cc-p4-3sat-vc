# =============================================================================
# Funciones comunes para registrar pruebas del programa completo.
# Este fichero no define pruebas: lo incluye tests/CMakeLists.txt antes que
# los demás para que todos puedan usar estas funciones.
# =============================================================================

# -----------------------------------------------------------------------------
# registrar_test_valida(<nombre>)
#
# Para instancias/entradas/<nombre>.json, que debe ser válida:
#   1. limpiar_<nombre>:  borra la salida de una ejecución anterior, para no
#                         comparar un fichero antiguo si el programa no escribe.
#   2. generar_<nombre>:  ejecuta el programa.
#   3. comparar_<nombre>: compara con instancias/salidas/<nombre>.json.
# Se encadenan con fixtures porque CTest no garantiza el orden de ejecución.
# Los fixtures "generada_<nombre>" se pueden reutilizar desde otros ficheros.
# -----------------------------------------------------------------------------
function(registrar_test_valida nombre_fichero)
  set(ruta_salida "${DIRECTORIO_SALIDAS_PRUEBAS}/${nombre_fichero}.json")

  add_test(NAME "limpiar_${nombre_fichero}"
           COMMAND ${CMAKE_COMMAND} -E remove -f "${ruta_salida}")
  set_tests_properties("limpiar_${nombre_fichero}" PROPERTIES
                       FIXTURES_SETUP "limpia_${nombre_fichero}"
                       LABELS validas)

  add_test(NAME "generar_${nombre_fichero}"
           COMMAND reduccion "${DIRECTORIO_ENTRADAS}/${nombre_fichero}.json" "${ruta_salida}")
  set_tests_properties("generar_${nombre_fichero}" PROPERTIES
                       FIXTURES_REQUIRED "limpia_${nombre_fichero}"
                       FIXTURES_SETUP "generada_${nombre_fichero}"
                       LABELS validas)

  add_test(NAME "comparar_${nombre_fichero}"
           COMMAND ${CMAKE_COMMAND} -E compare_files --ignore-eol
                   "${ruta_salida}"
                   "${DIRECTORIO_SALIDAS_ESPERADAS}/${nombre_fichero}.json")
  set_tests_properties("comparar_${nombre_fichero}" PROPERTIES
                       FIXTURES_REQUIRED "generada_${nombre_fichero}"
                       LABELS validas)
endfunction()

# -----------------------------------------------------------------------------
# registrar_test_error(<nombre> <expresion_esperada>)
#
# Ejecuta el programa con instancias/entradas/<nombre>.json y comprueba que el
# mensaje contiene <expresion_esperada> (expresión regular).
# Se comprueba el MENSAJE con PASS_REGULAR_EXPRESSION y no solo que falle:
# con WILL_FAIL, una violación de segmento también contaría como "fallo
# esperado" y la prueba pasaría sin detectar el problema.
# -----------------------------------------------------------------------------
function(registrar_test_error nombre_fichero expresion_esperada)
  add_test(NAME "${nombre_fichero}"
           COMMAND reduccion "${DIRECTORIO_ENTRADAS}/${nombre_fichero}.json"
                             "${DIRECTORIO_SALIDAS_PRUEBAS}/${nombre_fichero}.json")
  set_tests_properties("${nombre_fichero}" PROPERTIES
                       PASS_REGULAR_EXPRESSION "${expresion_esperada}"
                       LABELS errores)
  # Se guarda el nombre para comprobar al final que no falta ningún error-*.json.
  set_property(GLOBAL APPEND PROPERTY ERRORES_REGISTRADOS "${nombre_fichero}")
endfunction()

# -----------------------------------------------------------------------------
# comprobar_errores_registrados()
#
# Detiene la configuración si hay un fichero error-*.json sin su prueba: una
# entrada de error sin mensaje esperado no comprobaría nada.
# -----------------------------------------------------------------------------
function(comprobar_errores_registrados)
  file(GLOB ficheros_error CONFIGURE_DEPENDS "${DIRECTORIO_ENTRADAS}/error-*.json")
  get_property(errores_registrados GLOBAL PROPERTY ERRORES_REGISTRADOS)
  foreach(ruta_fichero IN LISTS ficheros_error)
    get_filename_component(nombre_fichero "${ruta_fichero}" NAME_WE)
    if(NOT nombre_fichero IN_LIST errores_registrados)
      message(FATAL_ERROR
              "${nombre_fichero}.json no tiene prueba: registradla en "
              "tests/programa/errores.cmake con el mensaje esperado.")
    endif()
  endforeach()
endfunction()
