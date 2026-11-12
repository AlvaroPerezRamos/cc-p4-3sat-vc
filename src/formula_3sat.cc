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
 * @file formula_3sat.cc
 * @brief Implementación de la clase Formula3SAT.
 */

#include "../include/formula_3sat.h"

#include <utility>

#include "../include/errores.h"

Formula3SAT::Formula3SAT(std::vector<std::string> nombres_variables,
                         std::vector<Clausula> clausulas)
    : nombres_variables_(std::move(nombres_variables)), clausulas_(std::move(clausulas)) {
  // Invariante de la clase: todo literal apunta a una variable existente.
  // LectorFormula ya lo comprueba, pero la clase no debe depender de ello.
  for (std::size_t indice_clausula = 0; indice_clausula < clausulas_.size(); ++indice_clausula) {
    for (const Literal& literal : clausulas_[indice_clausula]) {
      if (literal.indice_variable >= nombres_variables_.size()) {
        throw ErrorClausula("Cláusula " + std::to_string(indice_clausula) +
                            ": índice de variable fuera de rango (" +
                            std::to_string(literal.indice_variable) + ")");
      }
    }
  }
}

std::size_t Formula3SAT::NumVariables() const {
  return nombres_variables_.size();
}

std::size_t Formula3SAT::NumClausulas() const {
  return clausulas_.size();
}

const std::string& Formula3SAT::NombreVariable(std::size_t indice_variable) const {
  return nombres_variables_.at(indice_variable);
}

const std::vector<std::string>& Formula3SAT::NombresVariables() const {
  return nombres_variables_;
}

const std::vector<Clausula>& Formula3SAT::Clausulas() const {
  return clausulas_;
}

std::string Formula3SAT::LiteralATexto(const Literal& literal) const {
  return (literal.negado ? "-" : "") + NombreVariable(literal.indice_variable);
}