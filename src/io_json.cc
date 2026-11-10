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

// Lee un fichero JSON y devuelve la fórmula 3SAT correspondiente. Lanza ErrorFormato si hay algún error.
Formula3SAT LectorJSON::leer_fichero(const std::string& ruta) {
  std::ifstream file(ruta);
  if (!file) throw ErrorFormato("No se puede abrir el fichero: " + ruta);
  std::stringstream ss;
  ss << file.rdbuf();
  return leer_cadena(ss.str());
}

// Lee una cadena JSON y devuelve la fórmula 3SAT correspondiente. Lanza ErrorFormato si hay algún error.
Formula3SAT LectorJSON::leer_cadena(const std::string& texto) {
  json j = json::parse(texto, nullptr, /*allow_exceptions=*/false);
  if (j.is_discarded()) throw ErrorFormato("JSON mal formado");
  return desde_json(j);
}
