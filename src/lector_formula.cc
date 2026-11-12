/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Lucas de Vera Gil - alu0101550145@ull.edu.es
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 10/11/2026
 * @file lector_formula.cc
 * @brief Implementación de la clase LectorFormula.
 *
 * Cada regla de validación de docs/formato.md se comprueba en un único sitio
 * y lanza la subclase de ErrorFormato correspondiente, con un mensaje que
 * indica dónde está el fallo.
 */

#include "../include/lector_formula.h"

#include <fstream>
#include <sstream>
#include <unordered_map>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

#include "../include/errores.h"

using Json = nlohmann::json;

namespace {

/** @brief Índice de cada variable a partir de su nombre. */
using IndicePorNombre = std::unordered_map<std::string, std::size_t>;

/**
 * @brief Devuelve el campo pedido de un objeto JSON.
 *
 * El nombre se recibe como const char* y no como const std::string& para que
 * las llamadas con un literal no creen un std::string temporal: GCC >= 13
 * avisaría (-Wdangling-reference) de que la referencia devuelta podría
 * depender de ese temporal.
 * @param objeto_json Objeto JSON en el que se busca el campo.
 * @param nombre_campo Nombre del campo.
 * @return Referencia al valor del campo.
 * @throw ErrorCampo Si el campo no existe.
 */
const Json& ExigirCampo(const Json& objeto_json, const char* nombre_campo) {
  if (!objeto_json.contains(nombre_campo)) {
    throw ErrorCampo("Falta el campo obligatorio \"" + std::string(nombre_campo) + "\"");
  }
  return objeto_json.at(nombre_campo);
}

/**
 * @brief Comprueba que el campo "problema" vale "3SAT".
 * @param raiz_json Objeto raíz de la entrada.
 * @throw ErrorCampo Si falta el campo o su valor no es "3SAT".
 */
void ValidarProblema(const Json& raiz_json) {
  const Json& campo_problema = ExigirCampo(raiz_json, "problema");
  if (!campo_problema.is_string() || campo_problema.get<std::string>() != "3SAT") {
    throw ErrorCampo("El campo \"problema\" debe ser \"3SAT\"");
  }
}

/**
 * @brief Lee la lista de variables y rellena el índice nombre -> posición.
 * @param raiz_json Objeto raíz de la entrada.
 * @param indice_por_nombre Mapa que se rellena con el índice de cada variable.
 * @return Nombres de las variables, en el orden de la entrada.
 * @throw ErrorCampo Si falta "variables" o no es una lista no vacía.
 * @throw ErrorVariable Si algún nombre no es una cadena, está vacío, empieza
 * por '-' o está repetido.
 */
std::vector<std::string> LeerVariables(const Json& raiz_json, IndicePorNombre& indice_por_nombre) {
  const Json& campo_variables = ExigirCampo(raiz_json, "variables");
  if (!campo_variables.is_array() || campo_variables.empty()) {
    throw ErrorCampo("\"variables\" debe ser una lista no vacía");
  }
  std::vector<std::string> nombres_variables;
  for (std::size_t indice_variable = 0; indice_variable < campo_variables.size();
       ++indice_variable) {
    const std::string prefijo_error = "Variable " + std::to_string(indice_variable) + ": ";
    const Json& valor_variable = campo_variables[indice_variable];
    if (!valor_variable.is_string()) {
      throw ErrorVariable(prefijo_error + "debe ser una cadena");
    }
    std::string nombre_variable = valor_variable.get<std::string>();
    if (nombre_variable.empty()) {
      throw ErrorVariable(prefijo_error + "el nombre no puede estar vacío");
    }
    if (nombre_variable.front() == '-') {
      throw ErrorVariable(prefijo_error + "el nombre \"" + nombre_variable +
                          "\" no puede empezar por '-'");
    }
    if (!indice_por_nombre.emplace(nombre_variable, indice_variable).second) {
      throw ErrorVariable(prefijo_error + "nombre duplicado \"" + nombre_variable + "\"");
    }
    nombres_variables.push_back(std::move(nombre_variable));
  }
  return nombres_variables;
}

/**
 * @brief Convierte el texto de un literal ("x1" o "-x1") en un Literal.
 * @param valor_literal Valor JSON del literal.
 * @param indice_por_nombre Índice de las variables declaradas.
 * @param prefijo_error Texto que identifica la cláusula en los mensajes de error.
 * @return Literal con el índice de su variable y su signo.
 * @throw ErrorClausula Si el literal no es una cadena, está vacío o usa una
 * variable no declarada.
 */
Literal LeerLiteral(const Json& valor_literal, const IndicePorNombre& indice_por_nombre,
                    const std::string& prefijo_error) {
  if (!valor_literal.is_string()) {
    throw ErrorClausula(prefijo_error + "los literales deben ser cadenas");
  }
  const std::string texto_literal = valor_literal.get<std::string>();
  const bool negado = !texto_literal.empty() && texto_literal.front() == '-';
  const std::string nombre_variable = negado ? texto_literal.substr(1) : texto_literal;
  if (nombre_variable.empty()) {
    throw ErrorClausula(prefijo_error + "literal vacío \"" + texto_literal + "\"");
  }
  const auto posicion_variable = indice_por_nombre.find(nombre_variable);
  if (posicion_variable == indice_por_nombre.end()) {
    throw ErrorClausula(prefijo_error + "variable no declarada en el literal \"" +
                        texto_literal + "\"");
  }
  return Literal{posicion_variable->second, negado};
}

/**
 * @brief Lee la lista de cláusulas.
 * @param raiz_json Objeto raíz de la entrada.
 * @param indice_por_nombre Índice de las variables declaradas.
 * @return Cláusulas, en el orden de la entrada.
 * @throw ErrorCampo Si falta "clausulas" o no es una lista.
 * @throw ErrorClausula Si no hay cláusulas, alguna no es una lista o no tiene
 * exactamente 3 literales, o algún literal no es válido.
 */
std::vector<Clausula> LeerClausulas(const Json& raiz_json,
                                    const IndicePorNombre& indice_por_nombre) {
  const Json& campo_clausulas = ExigirCampo(raiz_json, "clausulas");
  if (!campo_clausulas.is_array()) {
    throw ErrorCampo("\"clausulas\" debe ser una lista");
  }
  if (campo_clausulas.empty()) {
    throw ErrorClausula("Debe haber al menos 1 cláusula");
  }
  std::vector<Clausula> clausulas;
  for (std::size_t indice_clausula = 0; indice_clausula < campo_clausulas.size();
       ++indice_clausula) {
    const std::string prefijo_error = "Cláusula " + std::to_string(indice_clausula) + ": ";
    const Json& valor_clausula = campo_clausulas[indice_clausula];
    if (!valor_clausula.is_array()) {
      throw ErrorClausula(prefijo_error + "debe ser una lista");
    }
    if (valor_clausula.size() != 3) {
      throw ErrorClausula(prefijo_error + "se esperaban 3 literales y hay " +
                          std::to_string(valor_clausula.size()));
    }
    Clausula clausula{};
    for (std::size_t posicion = 0; posicion < clausula.size(); ++posicion) {
      clausula[posicion] = LeerLiteral(valor_clausula[posicion], indice_por_nombre, prefijo_error);
    }
    clausulas.push_back(clausula);
  }
  return clausulas;
}

}  // namespace

Formula3SAT LectorFormula::LeerFichero(const std::string& ruta_fichero) {
  std::ifstream fichero_entrada(ruta_fichero);
  if (!fichero_entrada) {
    throw ErrorFichero("No se puede abrir el fichero \"" + ruta_fichero + "\"");
  }
  std::ostringstream contenido_fichero;
  contenido_fichero << fichero_entrada.rdbuf();
  return LeerCadena(contenido_fichero.str());
}

Formula3SAT LectorFormula::LeerCadena(const std::string& texto_json) {
  Json raiz_json;
  try {
    raiz_json = Json::parse(texto_json);
  } catch (const Json::parse_error& error_parseo) {
    // Se traduce a la jerarquía propia conservando la línea y columna del fallo.
    throw ErrorJsonMalFormado(std::string("JSON mal formado: ") + error_parseo.what());
  }
  if (!raiz_json.is_object()) {
    throw ErrorJsonMalFormado("La raíz del JSON debe ser un objeto");
  }
  ValidarProblema(raiz_json);
  IndicePorNombre indice_por_nombre;
  std::vector<std::string> nombres_variables = LeerVariables(raiz_json, indice_por_nombre);
  std::vector<Clausula> clausulas = LeerClausulas(raiz_json, indice_por_nombre);
  return Formula3SAT(std::move(nombres_variables), std::move(clausulas));
}