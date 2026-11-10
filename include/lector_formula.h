/**
 * @file io_json.hpp
 * @date-creation = 10-11-2026
 * @date-last-modification = -
 * @brief Fichero cabecera de la clase LectorJSON, que permite leer una
 *        fórmula 3SAT desde un fichero o una cadena de texto en formato JSON.
 */

#ifndef IO_JSON_HPP
#define IO_JSON_HPP

#include <string>

#include <nlohmann/json.hpp>

#include "formula_3sat.h"
#include "errores.h"

class LectorJSON {
 public:
  static Formula3SAT leer_fichero(const std::string& ruta);
  static Formula3SAT leer_cadena(const std::string& texto);

 private:
  static Formula3SAT desde_json(const nlohmann::json& j);
};

#endif // IO_JSON_HPP