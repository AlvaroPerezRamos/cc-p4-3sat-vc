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
 * @file formula_vertex_cover.h
 * @brief Definición de Vertice, Arista y la clase FormulaVertexCover, que
 * representa un grafo
 *
 */

#ifndef FORMULA_VERTEX_COVER_
#define FORMULA_VERTEX_COVER_

#include <cstddef>
#include <string>
#include <vector>
#include "formula_3sat.h"

/** @brief Un vértice del grafo. */
struct Vertice {
  std::size_t indice_vertice;  ///< Índice del vértice, desde 0.
  std::string nombre; ///< Nombre del literal o su negado
  bool esVariable; ///< false si proviene de una clausula
  int clausulaOrigen = -1;
};

/** @brief Una arista del grafo */
struct Arista {
  Vertice vertice1;
  Vertice vertice2;
};

/** @brief Fórmula Vertex Cover */
class FormulaVertexCover {
 public:
  /**
   * @brief Constructor.
   * @param vertices Conjunto de vértices
   * @param aristas Conjunto de aristas
   * @param b parámetro de cobertura
   * @throw 
   */
  FormulaVertexCover(std::vector<Vertice> vertices, std::vector<Arista> aristas, int b);

  /**
   * @brief Devuelve el número de vértices de la fórmula.
   * @return n, el número de vértices.
   */
  std::size_t NumVertices() const;

  /**
   * @brief Devuelve el número de aristas de la fórmula.
   * @return m, el número de aristas.
   */
  std::size_t NumAristas() const;

  /**
   * @brief Devuelve un vértice a partir de su índice.
   * @param indice_variable Índice del vértice, desde 0.
   * @return Vertice
   * @throw std::out_of_range Si el índice no corresponde a ningún vértice.
   */
  const Vertice& getVertice(std::size_t indice_vertice) const;

  /**
   * @brief Devuelve todos los vértices.
   * @return Vértices, ordenados por índice.
   */
  const std::vector<Vertice>& getVertices() const;

  /**
   * @brief Devuelve todas las aristas de la fórmula.
   * @return Aristas
   */
  const std::vector<Clausula>& getAristas() const;

  /**
   * @brief Devuelve el valor de B.
   * @return b
   */
  const int& getB() const;

 private:
  std::vector<Vertice> vertices_;
  std::vector<Arista> aristas_;
  int b_;
};

// Función de transformación polinomial en pseudocódigo
FormulaVertexCover Transformar(Formula3SAT problema);
/*{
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
}*/

#endif  // FORMULA_VERTEX_COVER_