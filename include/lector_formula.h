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
 * @file lector_formula.h
 * @brief Definición de la clase LectorFormula, que lee y valida una
 * instancia de 3SAT en JSON según docs/formato.md.
 */

#ifndef LECTOR_FORMULA_H_
#define LECTOR_FORMULA_H_

#include <string>

#include "formula_3sat.h"

/**
 * @brief Lectura de instancias de 3SAT en formato JSON.
 *
 * No guarda estado, por lo que sus métodos son estáticos. El detalle de
 * nlohmann/json queda oculto en el .cc: quien incluye esta cabecera no
 * depende de la librería.
 */
class LectorFormula {
 public:
  /**
   * @brief Lee la instancia de 3SAT contenida en un fichero.
   * @param ruta_fichero Ruta del fichero JSON de entrada.
   * @return Fórmula leída y validada.
   * @throw ErrorFichero Si el fichero no existe, no es un fichero regular o
   * no se puede abrir.
   * @throw ErrorFormato (o una subclase) Si el contenido no es válido.
   */
  static Formula3SAT LeerFichero(const std::string& ruta_fichero);

  /**
   * @brief Lee la instancia de 3SAT contenida en una cadena JSON. Pensado
   * para las pruebas: evita tener que crear ficheros.
   * @param texto_json Texto JSON de la instancia.
   * @return Fórmula leída y validada.
   * @throw ErrorJsonMalFormado Si el texto no es un JSON bien formado, su
   * raíz no es un objeto o algún objeto contiene una clave repetida.
   * @throw ErrorCampo Si falta un campo obligatorio o tiene un tipo incorrecto.
   * @throw ErrorVariable Si algún nombre de variable no es válido.
   * @throw ErrorClausula Si alguna cláusula o literal no es válido.
   */
  static Formula3SAT LeerCadena(const std::string& texto_json);
};

#endif  // LECTOR_FORMULA_H_