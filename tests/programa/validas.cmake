# =============================================================================
# Entradas válidas: la salida generada debe ser igual a la esperada.
#
# Se registran AUTOMÁTICAMENTE: cada fichero de instancias/salidas/ es una
# prueba, con su entrada del mismo nombre en instancias/entradas/. Para añadir
# una basta con crear los dos ficheros; no hay que tocar este fichero.
# =============================================================================

file(GLOB ficheros_salida_esperada CONFIGURE_DEPENDS "${DIRECTORIO_SALIDAS_ESPERADAS}/*.json")

foreach(ruta_salida_esperada IN LISTS ficheros_salida_esperada)
  get_filename_component(nombre_fichero "${ruta_salida_esperada}" NAME_WE)
  if(NOT EXISTS "${DIRECTORIO_ENTRADAS}/${nombre_fichero}.json")
    message(FATAL_ERROR "Falta la entrada instancias/entradas/${nombre_fichero}.json "
                        "de la salida esperada instancias/salidas/${nombre_fichero}.json")
  endif()
  registrar_test_valida(${nombre_fichero})
endforeach()

# Una entrada ejemplo-* o limite-* sin salida esperada es casi siempre un olvido.
file(GLOB ficheros_entrada_valida CONFIGURE_DEPENDS
     "${DIRECTORIO_ENTRADAS}/ejemplo-*.json" "${DIRECTORIO_ENTRADAS}/limite-*.json")
foreach(ruta_entrada IN LISTS ficheros_entrada_valida)
  get_filename_component(nombre_fichero "${ruta_entrada}" NAME_WE)
  if(NOT EXISTS "${DIRECTORIO_SALIDAS_ESPERADAS}/${nombre_fichero}.json")
    message(FATAL_ERROR "Falta la salida esperada instancias/salidas/${nombre_fichero}.json "
                        "de la entrada válida instancias/entradas/${nombre_fichero}.json")
  endif()
endforeach()
