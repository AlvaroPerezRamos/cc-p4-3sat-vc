/**
 * @file io_json.cc
 * @date-creation = 10-11-2026
 * @date-last-modification = -
 * @brief Fichero que define los métodos de la clase LectorJSON, 
 *        que permite leer una fórmula 3SAT desde un fichero o una cadena de texto en formato JSON.
 */

#include "lector_formula.h"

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

// Valida el JSON y construye la fórmula. Lanza ErrorFormato si hay algún error.
Formula3SAT LectorJSON::desde_json(const json& j) {
  if (!j.is_object()) throw ErrorFormato("La raíz debe ser un objeto JSON");

  // --- Tipo de problema
  const json& problema = exigir_campo(j, "problema");
  if (!problema.is_string() || problema.get<std::string>() != "3SAT") {
    throw ErrorFormato("El campo \"problema\" debe ser \"3SAT\"");
  }

  // --- variables
  const json& vars = exigir_campo(j, "variables");
  if (!vars.is_array() || vars.empty()) {
    throw ErrorFormato("\"variables\" debe ser una lista no vacía");
  }
  std::vector<std::string> nombres;
  std::unordered_map<std::string, int> indice;
  for (size_t i = 0; i < vars.size(); ++i) {
    if (!vars[i].is_string()) {
      throw ErrorFormato("Variable " + std::to_string(i) + ": debe ser una cadena");
    }
    std::string n = vars[i].get<std::string>();
    if (n.empty() || n[0] == '-') {
      throw ErrorFormato("Variable " + std::to_string(i) +
                         ": nombre vacío o que empieza por '-'");
    }
    if (!indice.emplace(n, static_cast<int>(i)).second) {
      throw ErrorFormato("Variable duplicada: \"" + n + "\"");
    }
    nombres.push_back(std::move(n));
  }

  // --- cláusulas
  const json& conj_clausulas = exigir_campo(j, "clausulas");
  if (!conj_clausulas.is_array()) {
    throw ErrorFormato("\"clausulas\" debe ser una lista");
  }
  if (conj_clausulas.empty()) {
    throw ErrorFormato("Debe haber al menos 1 cláusula");
  }
  std::vector<Clausula> clausulas;
  for (size_t i = 0; i < conj_clausulas.size(); ++i) {
    const std::string pref = "Cláusula " + std::to_string(i) + ": ";
    const json& clausula = conj_clausulas[i];
    if (!clausula.is_array()) throw ErrorFormato(pref + "debe ser una lista");
    if (clausula.size() != 3) {
      throw ErrorFormato(pref + "se esperaban 3 literales, hay " +
                         std::to_string(clausula.size()));
    }
    Clausula clausula_nueva{};
    for (size_t k = 0; k < 3; ++k) {
      if (!clausula[k].is_string()) {
        throw ErrorFormato(pref + "los literales deben ser cadenas");
      }
      std::string token = clausula[k].get<std::string>();
      bool negado = !token.empty() && token[0] == '-';
      std::string nombre = negado ? token.substr(1) : token;
      auto it = indice.find(nombre);
      if (it == indice.end()) {
        throw ErrorFormato(pref + "variable no declarada en el literal \"" + token + "\"");
      }
      clausula_nueva[k] = Literal{it->second, negado};
    }
    clausulas.push_back(clausula_nueva);
  }
  return Formula3SAT(std::move(nombres), std::move(clausulas));
}