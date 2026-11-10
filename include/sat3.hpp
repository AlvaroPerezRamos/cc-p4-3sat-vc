/**
 * @file sat3.hpp
 * @date-creation = 10-11-2026
 * @date-last-modification = -
 * @brief Fichero cabecera de la clase Formula3SAT, 
 * que representa una fórmula booleana en forma normal 
 * conjuntiva con cláusulas de 3 literales.
 */

#ifndef SAT3_HPP
#define SAT3_HPP

#include <array>
#include <string>
#include <vector>

// Recoge la creacion de un literal, que es una variable o su negación.
struct Literal {
  int variable;
  bool negado;

  bool operator==(const Literal& o) const {
    return variable == o.variable && negado == o.negado;
  }
};

// Se define un alias "Clausula" que representa el conjunto de tres literaless.
using Clausula = std::array<Literal, 3>;

#endif // SAT3_HPP