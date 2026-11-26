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
 * @file reductor_3sat_a_vc.h
 * @brief Definición de la clase Reductor3SATaVC, que aplica la reducción
 * polinomial de Garey y Johnson de 3SAT a Vertex Cover.
 */

#ifndef REDUCTOR_3SAT_A_VC_H_
#define REDUCTOR_3SAT_A_VC_H_

#include "formula_3sat.h"
#include "instancia_vc.h"

/**
 * @brief Transformación de una instancia de 3SAT en una de Vertex Cover.
 *
 * No guarda estado, por lo que su método es estático.
 */
class Reductor3SATaVC {
 public:
  /**
   * @brief Transforma una fórmula de 3SAT en la instancia equivalente de
   * Vertex Cover, con la numeración y el orden de docs/formato.md.
   *
   * Con n variables y m cláusulas genera 2n + 3m vértices, n + 6m aristas y
   * la cota B = n + 2m, en tiempo O(n + m).
   * @param formula Fórmula de 3SAT que se transforma.
   * @return Instancia de Vertex Cover equivalente.
   */
  static InstanciaVC Reducir(const Formula3SAT& formula);
};

#endif  // REDUCTOR_3SAT_A_VC_H_