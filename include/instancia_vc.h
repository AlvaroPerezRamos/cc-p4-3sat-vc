/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Andrés David Riera Rivera - alu0101618654@ull.edu.es
 * @date 19/11/2026
 * @file instancia_vc.h
 * @brief Definición de Vertice, Arista y la clase InstanciaVC, que
 * representa una instancia de Vertex Cover: un grafo no dirigido y una cota B.
 */

#ifndef INSTANCIA_VC_H_
#define INSTANCIA_VC_H_

#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

/** @brief Un vértice del grafo, con la información de su origen en la fórmula. */
struct Vertice {
  std::size_t indice_vertice;                  ///< Índice del vértice, desde 0.
  std::string nombre;                          ///< Literal que representa ("x1" o "-x1").
  bool es_variable;                            ///< false si proviene de una cláusula.
  std::optional<std::size_t> indice_clausula;  ///< Cláusula de origen; vacío si es de variable.
};

/** @brief Arista no dirigida: par de índices de los vértices que une. */
using Arista = std::pair<std::size_t, std::size_t>;

/** @brief Instancia de Vertex Cover: grafo G = (V, E) y cota B. */
class InstanciaVC {
 public:
  /**
   * @brief Constructor.
   * @param vertices Vértices del grafo; el de la posición i debe tener índice i.
   * @param aristas Aristas del grafo.
   * @param cota Cota B del tamaño de la cobertura.
   * @throw ErrorInstancia Si algún vértice no tiene el índice de su posición,
   * alguna arista está fuera de rango o une un vértice consigo mismo, o la cota
   * no está en [1, |V|].
   */
  InstanciaVC(std::vector<Vertice> vertices, std::vector<Arista> aristas, std::size_t cota);

  /**
   * @brief Devuelve el número de vértices del grafo.
   * @return |V|, el número de vértices.
   */
  std::size_t NumVertices() const;

  /**
   * @brief Devuelve el número de aristas del grafo.
   * @return |E|, el número de aristas.
   */
  std::size_t NumAristas() const;

  /**
   * @brief Devuelve todos los vértices.
   * @return Vértices, ordenados por índice.
   */
  const std::vector<Vertice>& Vertices() const;

  /**
   * @brief Devuelve todas las aristas.
   * @return Aristas, en el orden en que se generaron.
   */
  const std::vector<Arista>& Aristas() const;

  /**
   * @brief Devuelve la cota de la cobertura.
   * @return B.
   */
  std::size_t Cota() const;

 private:
  std::vector<Vertice> vertices_;
  std::vector<Arista> aristas_;
  std::size_t cota_;
};

#endif  // INSTANCIA_VC_H_