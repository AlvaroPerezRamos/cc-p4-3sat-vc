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
 * @file formula_3sat.h
 * @brief Definición de Literal, Clausula y la clase Formula3SAT, que
 * representa una fórmula booleana en forma normal conjuntiva con
 * exactamente 3 literales por cláusula.
 *
 * Internamente las variables se identifican por su índice (desde 0) en la
 * lista de nombres; los nombres solo se usan al leer y al escribir.
 */

#ifndef FORMULA_3SAT_H_
#define FORMULA_3SAT_H_

#include <array>
#include <cstddef>
#include <string>
#include <vector>

/** @brief Una variable o su negación. */
struct Literal {
  std::size_t indice_variable;  ///< Índice de la variable, desde 0.
  bool negado;                  ///< true si el literal es ¬x.

  /**
   * @brief Compara dos literales.
   * @param otro_literal Literal con el que se compara.
   * @return true si ambos literales se refieren a la misma variable con el
   * mismo signo.
   */
  bool operator==(const Literal& otro_literal) const {
    return indice_variable == otro_literal.indice_variable && negado == otro_literal.negado;
  }
};

/**
 * @brief Cláusula de 3SAT. El tamaño fijo del array garantiza, en el propio
 * tipo, que toda cláusula tiene exactamente 3 literales.
 */
using Clausula = std::array<Literal, 3>;

/** @brief Fórmula 3SAT: conjunción de cláusulas de 3 literales. */
class Formula3SAT {
 public:
  /**
   * @brief Constructor.
   * @param nombres_variables Nombres de las variables; su posición es su índice.
   * @param clausulas Cláusulas de la fórmula.
   * @throw ErrorClausula Si algún literal hace referencia a una variable inexistente.
   */
  Formula3SAT(std::vector<std::string> nombres_variables, std::vector<Clausula> clausulas);

  /**
   * @brief Devuelve el número de variables de la fórmula.
   * @return n, el número de variables.
   */
  std::size_t NumVariables() const;

  /**
   * @brief Devuelve el número de cláusulas de la fórmula.
   * @return m, el número de cláusulas.
   */
  std::size_t NumClausulas() const;

  /**
   * @brief Devuelve el nombre de una variable a partir de su índice.
   * @param indice_variable Índice de la variable, desde 0.
   * @return Nombre de la variable.
   * @throw std::out_of_range Si el índice no corresponde a ninguna variable.
   */
  const std::string& NombreVariable(std::size_t indice_variable) const;

  /**
   * @brief Devuelve los nombres de todas las variables.
   * @return Nombres de las variables, ordenados por índice.
   */
  const std::vector<std::string>& NombresVariables() const;

  /**
   * @brief Devuelve todas las cláusulas de la fórmula.
   * @return Cláusulas, en el orden de la entrada.
   */
  const std::vector<Clausula>& Clausulas() const;

  /**
   * @brief Convierte un literal en su representación textual.
   * @param literal Literal que se quiere representar.
   * @return Texto del literal según docs/formato.md: "x1" o "-x1".
   */
  std::string LiteralATexto(const Literal& literal) const;

 private:
  std::vector<std::string> nombres_variables_;
  std::vector<Clausula> clausulas_;
};

#endif  // FORMULA_3SAT_H_