# Comprueba que una entrada inválida termina con error, muestra el mensaje
# esperado y no crea el fichero de salida.
file(REMOVE "${SALIDA}")

execute_process(
  COMMAND "${PROGRAMA}" "${ENTRADA}" "${SALIDA}"
  RESULT_VARIABLE codigo
  ERROR_VARIABLE stderr
)

if(NOT "${codigo}" STREQUAL "1")
  message(FATAL_ERROR "Se esperaba código 1; se obtuvo: ${codigo}")
endif()

if(NOT "${stderr}" MATCHES "JSON mal formado")
  message(FATAL_ERROR "No se encontró el mensaje esperado: ${stderr}")
endif()

if(EXISTS "${SALIDA}")
  message(FATAL_ERROR "El programa creó la salida aunque la entrada era inválida")
endif()
