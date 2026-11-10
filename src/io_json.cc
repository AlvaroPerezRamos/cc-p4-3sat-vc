/**
 * @file io_json.cc
 * @date-creation = 10-11-2026
 * @date-last-modification = -
 * @brief Fichero que define los métodos de la clase LectorJSON, 
 *        que permite leer una fórmula 3SAT desde un fichero o una cadena de texto en formato JSON.
 */

#include "io_json.hpp"

#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>

using json = nlohmann::json;

namespace {
  // Función auxiliar que exige que un campo esté presente en el JSON y lo devuelve.
  const json& exigir_campo(const json& j, const std::string& campo) {
    if (!j.contains(campo)) {
      throw ErrorFormato("Falta el campo obligatorio \"" + campo + "\"");
    }
    return j.at(campo);
  }
}  // namespace
