/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Andrés David Riera Rivera - alu0101618654@ull.edu.es
 * @author Celia Pérez Martín - alu0101938981@ull.edu.es
 * @date 19/11/2026
 * @file formula_vertex_cover.cc
 * @brief Implementación de la clase FormulaVertexCover y de la
 *        función de transformación polinómica
 *
 */

 #include "../include/formula_vertex_cover.h"

 #include <utility>

#include "../include/errores.h"

FormulaVertexCover::FormulaVertexCover(std::vector<Vertice> vertices, std::vector<Arista> aristas, int b)
    : vertices_(std::move(vertices)), aristas_(std::move(aristas)), b_(b) {
      // Verificar que todas las aristas son válidas
      for (const auto& arista : aristas_) {
        if (arista.vertice1.indice_vertice >= vertices_.size() || arista.vertice2.indice_vertice >= vertices_.size()) {
          throw std::runtime_error("Arista inválida: vértice fuera de rango.");
        }
        if (arista.vertice1.indice_vertice == arista.vertice2.indice_vertice) {
          throw std::runtime_error("Arista inválida: vértices idénticos.");
        }
        if (arista.vertice1.indice_vertice < 0 || arista.vertice2.indice_vertice < 0) {
          throw std::runtime_error("Arista inválida: índice de vértice negativo.");
        }
      }
    }

std::size_t FormulaVertexCover::NumVertices() const {
  return vertices_.size();
}

std::size_t FormulaVertexCover::NumAristas() const {
  return aristas_.size();
}

const Vertice& FormulaVertexCover::getVertice(std::size_t indice_vertice) const {
  if (indice_vertice >= vertices_.size()) {
    throw std::out_of_range("Índice de vértice fuera de rango.");
  }
  return vertices_[indice_vertice];
}

const std::vector<Vertice>& FormulaVertexCover::getVertices() const {
  return vertices_;
}

const std::vector<Arista>& FormulaVertexCover::getAristas() const {
  return aristas_;
}

const int& FormulaVertexCover::getB() const {
  return b_;
}

/**
 * @brief Transforma un problema de 3SAT en un problema de Vertex Cover.
 * @param problema Problema de 3SAT a transformar.
 * @return Problema de Vertex Cover equivalente.
 */
FormulaVertexCover Transformar(Formula3SAT problema) {
  const std::size_t num_variables = problema.NumVariables();
  const std::size_t num_clausulas = problema.NumClausulas();
  const std::vector<Clausula>& clausulas = problema.Clausulas();

  std::vector<Vertice> vertices;
  std::vector<Arista> aristas;
  vertices.reserve(2 * num_variables + 3 * num_clausulas);
  aristas.reserve(num_variables + 6 * num_clausulas);

  // 1. Vértices y aristas de variable: x_i en 2i y -x_i en 2i + 1.
  for (std::size_t i = 0; i < num_variables; ++i) {
    const std::string& nombre = problema.NombreVariable(i);
    vertices.push_back({2 * i, nombre, true});
    vertices.push_back({2 * i + 1, "-" + nombre, true});
    aristas.push_back({vertices[2 * i], vertices[2 * i + 1]});
  }

  // 2. Vértices de cláusula y aristas de triángulo. El literal k de la
  //    cláusula j va en el vértice 2n + 3j + k.
  for (std::size_t j = 0; j < num_clausulas; ++j) {
    const std::size_t a = 2 * num_variables + 3 * j;
    for (std::size_t k = 0; k < 3; ++k) {
      vertices.push_back({a + k, problema.LiteralATexto(clausulas[j][k]), false,
                          static_cast<int>(j)});
    }
    aristas.push_back({vertices[a], vertices[a + 1]});
    aristas.push_back({vertices[a], vertices[a + 2]});
    aristas.push_back({vertices[a + 1], vertices[a + 2]});
  }

  // 3. Aristas de comunicación: [vértice de cláusula, vértice de variable
  //    del mismo literal]. El literal {i, negado} está en 2i + negado.
  for (std::size_t j = 0; j < num_clausulas; ++j) {
    for (std::size_t k = 0; k < 3; ++k) {
      const Literal& literal = clausulas[j][k];
      const std::size_t vertice_clausula = 2 * num_variables + 3 * j + k;
      const std::size_t vertice_variable =
          2 * literal.indice_variable + (literal.negado ? 1 : 0);
      aristas.push_back({vertices[vertice_clausula], vertices[vertice_variable]});
    }
  }

  // 4. Cota de la cobertura: B = n + 2m.
  const int b = static_cast<int>(num_variables + 2 * num_clausulas);

  return FormulaVertexCover(std::move(vertices), std::move(aristas), b);
}
