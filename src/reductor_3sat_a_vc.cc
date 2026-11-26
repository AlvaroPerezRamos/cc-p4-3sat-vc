/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Celia Pérez Martín - alu0101938981@ull.edu.es
 * @date 19/11/2026
 * @file reductor_3sat_a_vc.cc
 * @brief Implementación de la clase Reductor3SATaVC.
 */

#include "../include/reductor_3sat_a_vc.h"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

InstanciaVC Reductor3SATaVC::Reducir(const Formula3SAT& formula) {
  const std::size_t num_variables = formula.NumVariables();
  const std::size_t num_clausulas = formula.NumClausulas();
  const std::vector<Clausula>& clausulas = formula.Clausulas();

  std::vector<Vertice> vertices;
  std::vector<Arista> aristas;
  vertices.reserve(2 * num_variables + 3 * num_clausulas);
  aristas.reserve(num_variables + 6 * num_clausulas);

  // 1. Vértices y aristas de variable: x_i en 2i y -x_i en 2i + 1.
  for (std::size_t i = 0; i < num_variables; ++i) {
    const std::string& nombre_variable = formula.NombreVariable(i);
    vertices.push_back({2 * i, nombre_variable, true, std::nullopt});
    vertices.push_back({2 * i + 1, "-" + nombre_variable, true, std::nullopt});
    aristas.emplace_back(2 * i, 2 * i + 1);
  }

  // 2. Vértices de cláusula y aristas de triángulo. El literal k de la
  //    cláusula j va en el vértice 2n + 3j + k.
  for (std::size_t j = 0; j < num_clausulas; ++j) {
    const std::size_t primer_vertice_clausula = 2 * num_variables + 3 * j;
    for (std::size_t k = 0; k < 3; ++k) {
      vertices.push_back({primer_vertice_clausula + k, formula.LiteralATexto(clausulas[j][k]),
                          false, j});
    }
    aristas.emplace_back(primer_vertice_clausula, primer_vertice_clausula + 1);
    aristas.emplace_back(primer_vertice_clausula, primer_vertice_clausula + 2);
    aristas.emplace_back(primer_vertice_clausula + 1, primer_vertice_clausula + 2);
  }

  // 3. Aristas de comunicación: [vértice de cláusula, vértice de variable
  //    del mismo literal]. El literal {i, negado} está en 2i + negado.
  for (std::size_t j = 0; j < num_clausulas; ++j) {
    for (std::size_t k = 0; k < 3; ++k) {
      const Literal& literal = clausulas[j][k];
      const std::size_t vertice_clausula = 2 * num_variables + 3 * j + k;
      const std::size_t vertice_variable =
          2 * literal.indice_variable + (literal.negado ? 1 : 0);
      aristas.emplace_back(vertice_clausula, vertice_variable);
    }
  }

  // 4. Cota de la cobertura: B = n + 2m.
  const std::size_t cota = num_variables + 2 * num_clausulas;

  return InstanciaVC(std::move(vertices), std::move(aristas), cota);
}