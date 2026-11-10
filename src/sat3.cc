/**
 * @file sat3.cc
 * @date-creation = 10-11-2026
 * @date-last-modification = -
 * @brief Fichero que define los métodos de la clase Formula3SAT.
 */

#include "./include/sat3.hpp"

#include <stdexcept>

// Constructor de la clase Formula3SAT, que recibe un vector de nombres de variables y un vector de cláusulas.
Formula3SAT::Formula3SAT(std::vector<std::string> nombres,
                         std::vector<Clausula> clausulas)
    : nombres_(std::move(nombres)), clausulas_(std::move(clausulas)) {
  const int size = nombres_.size();
  for (const Clausula& clausula : clausulas_) {
    for (const Literal& literal : clausula) {
      if (literal.variable < 0 || literal.variable >= size) {
        throw std::invalid_argument("Literal con índice de variable fuera de rango");
      }
    }
  }
}

// Devuelve el número de variables en la fórmula.
int Formula3SAT::num_variables() const { 
  return static_cast<int>(nombres_.size()); 
}

// Devuelve el número de cláusulas en la fórmula.
int Formula3SAT::num_clausulas() const { 
  return static_cast<int>(clausulas_.size()); 
}

// Devuelve una referencia constante al vector de nombres de variables.
const std::vector<std::string>& Formula3SAT::nombres() const { 
  return nombres_; 
}

// Devuelve una referencia constante al vector de cláusulas.
const std::vector<Clausula>& Formula3SAT::clausulas() const { 
  return clausulas_; 
}

// Convierte un literal en su representación de texto.
std::string Formula3SAT::literal_a_texto(Literal literal) const {
  return (literal.negado ? "-" : "") + nombres_.at(literal.variable);
}