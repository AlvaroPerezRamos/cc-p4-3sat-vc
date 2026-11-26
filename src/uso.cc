/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 10/11/2026
 * @file uso.cc
 * @brief Implementación del procesamiento de argumentos y de los mensajes
 * de uso y ayuda.
 */

#include "../include/uso.h"

#include <filesystem>
#include <system_error>

#include "../include/errores.h"

namespace {

/** @brief Número de argumentos esperados, sin contar el nombre del programa. */
constexpr int kArgumentosEsperados = 2;

/**
 * @brief Indica si un argumento es una petición de ayuda.
 * @param argumento Argumento de la línea de comandos.
 * @return true si el argumento es una petición de ayuda (-h o --help).
 */
bool EsPeticionAyuda(const std::string& argumento) {
  return argumento == "-h" || argumento == "--help";
}

/**
 * @brief Indica si dos rutas corresponden al mismo fichero, aunque estén
 * escritas de forma distinta (por ejemplo, "datos.json" y "./datos.json").
 *
 * Se usa std::filesystem::equivalent, que compara el fichero real y no el
 * texto de la ruta. Si alguna de las dos rutas no existe, no pueden ser el
 * mismo fichero: equivalent informa del error en codigo_error y devuelve false.
 * @param ruta_entrada Ruta del fichero de entrada.
 * @param ruta_salida Ruta del fichero de salida.
 * @return true si ambas rutas existen y corresponden al mismo fichero.
 */
bool SonElMismoFichero(const std::string& ruta_entrada, const std::string& ruta_salida) {
  std::error_code codigo_error;
  return std::filesystem::equivalent(ruta_entrada, ruta_salida, codigo_error);
}

}  // namespace

Argumentos ProcesarArgumentos(int argc, char* argv[]) {
  Argumentos argumentos;
  // La ayuda tiene prioridad sobre cualquier otro argumento.
  for (int posicion = 1; posicion < argc; ++posicion) {
    if (EsPeticionAyuda(argv[posicion])) {
      argumentos.mostrar_ayuda = true;
      return argumentos;
    }
  }
  const int argumentos_recibidos = argc - 1;
  if (argumentos_recibidos != kArgumentosEsperados) {
    throw ErrorArgumentos("Se esperaban " + std::to_string(kArgumentosEsperados) +
                          " argumentos y se han recibido " +
                          std::to_string(argumentos_recibidos));
  }
  argumentos.ruta_entrada = argv[1];
  argumentos.ruta_salida = argv[2];
  if (SonElMismoFichero(argumentos.ruta_entrada, argumentos.ruta_salida)) {
    throw ErrorArgumentos("La entrada y la salida son el mismo fichero (\"" +
                          argumentos.ruta_entrada + "\"); se sobrescribiría la entrada");
  }
  return argumentos;
}

void MostrarUso(std::ostream& flujo_salida, const std::string& nombre_programa) {
  flujo_salida << "Uso: " << nombre_programa << " <entrada_3sat.json> <salida_vc.json>\n"
               << "Pruebe '" << nombre_programa << " --help' para más información.\n";
}

void MostrarAyuda(std::ostream& flujo_salida, const std::string& nombre_programa) {
  flujo_salida
      << "Uso: " << nombre_programa << " <entrada_3sat.json> <salida_vc.json>\n"
      << "\n"
      << "Transforma una instancia de 3SAT en la instancia equivalente de\n"
      << "Vertex Cover mediante la reducción polinomial de Garey y Johnson.\n"
      << "\n"
      << "Argumentos:\n"
      << "  entrada_3sat.json   Fichero JSON con la instancia de 3SAT.\n"
      << "  salida_vc.json      Fichero JSON donde se escribe la instancia de Vertex Cover.\n"
      << "\n"
      << "Opciones:\n"
      << "  -h, --help          Muestra esta ayuda y termina.\n"
      << "\n"
      << "El formato de ambos ficheros está descrito en docs/formato.md.\n"
      << "La salida no puede ser el mismo fichero que la entrada.\n"
      << "Si la entrada no es válida, el programa muestra el motivo, termina con\n"
      << "código 1 y no crea el fichero de salida.\n"
      << "Si el fichero de salida ya existe, se sobrescribe y se muestra un aviso.\n";
}