/**
 * @file main.cc
 * @brief Punto de entrada del programa de reducción 3SAT -> Vertex Cover.
 *
 * Archivo provisional: solo comprueba que el proyecto compila y que la
 * librería nlohmann/json está disponible. Lo sustituirá el rol D/E.
 */

#include <iostream>

#include <nlohmann/json.hpp>

#include "errores.h"
#include "lector_formula.h"

int main(int argc, char* argv[]) {
  nlohmann::json estado_proyecto = {{"proyecto", "3SAT -> VC"}, {"estado", "en construcción"}};
  std::cout << estado_proyecto.dump(2) << std::endl;
  if (argc != 2) {
    std::cerr << "Uso: " << argv[0] << " entrada.json\n";
    return 1;
  }
  try {
    Formula3SAT file = LectorJSON::leer_fichero(argv[1]);

    std::cout << "Variables (" << file.num_variables() << "):";
    for (const std::string& n : file.nombres()) std::cout << ' ' << n;
    std::cout << "\n\nClausulas (" << file.num_clausulas() << "):\n";

    for (int i = 0; i < file.num_clausulas(); ++i) {
      const Clausula& c = file.clausulas()[i];
      std::cout << "  " << i << ": ("
                << file.literal_a_texto(c[0]) << " v "
                << file.literal_a_texto(c[1]) << " v "
                << file.literal_a_texto(c[2]) << ")\n";
    }
  } catch (const ErrorFormato& e) {
    std::cerr << "Error de formato: " << e.what() << '\n';
    return 1;
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}