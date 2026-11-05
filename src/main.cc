/**
 * @file main.cc
 * @brief Punto de entrada del programa de reducción 3SAT -> Vertex Cover.
 *
 * Archivo provisional: solo comprueba que el proyecto compila y que la
 * librería nlohmann/json está disponible. Lo sustituirá el rol D/E.
 */

#include <iostream>

#include <nlohmann/json.hpp>

int main() {
  nlohmann::json estado_proyecto = {{"proyecto", "3SAT -> VC"}, {"estado", "en construcción"}};
  std::cout << estado_proyecto.dump(2) << std::endl;
  return 0;
}