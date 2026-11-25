/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Andrés David Riera Rivera - alu0101618654@ull.edu.es
 * @author 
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
  // pseudocódigo de la transformación
  /*
  Map <string, int> clavesVariables
  vector vertices;
  vector aristas;
  Por cada variable del problema:
    Crear y añadir vertice y su negado al resultado
    Añadir claves a clavesVariables
    Añadir arista entre ambos vértices

  Por cada cláusula del problema
    Por cada vertice de la cláusula 
      Crear y añadir vertice al resultado
      Añadir vértice a variablesClausulas
      Añadir arista entre este vértice y su variable
    Añadir aristas entre los tres vértices
  
  // B
  int b = problema.getNumeroVariables + problema.getNumeroClausulas * 2

  FormulaVertexCover resultado;
  Devolver resultado 
  */ 
}