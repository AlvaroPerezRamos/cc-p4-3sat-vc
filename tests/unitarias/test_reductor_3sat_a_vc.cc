/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 03/12/2026
 * @file test_reductor_3sat_a_vc.cc
 * @brief Pruebas unitarias de Reductor3SATaVC: estructura del grafo de Garey y Johnson.
 */

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <vector>

#include "formula_3sat.h"
#include "instancia_vc.h"
#include "reductor_3sat_a_vc.h"

namespace {

/**
 * @brief Fórmula (x1 ∨ ¬x2 ∨ x3) ∧ (¬x1 ∨ x2 ∨ x3): n = 3 y m = 2.
 * @return La fórmula de ejemplo-correcto.json.
 */
Formula3SAT FormulaDeEjemplo() {
  return Formula3SAT({"x1", "x2", "x3"},
                     {{Literal{0, false}, Literal{1, true}, Literal{2, false}},
                      {Literal{0, true}, Literal{1, false}, Literal{2, false}}});
}

/**
 * @brief Indica si el grafo contiene la arista {extremo_a, extremo_b}, en cualquier orden.
 * @param instancia Instancia en la que se busca.
 * @param extremo_a Uno de los extremos.
 * @param extremo_b El otro extremo.
 * @return true si la arista existe.
 */
bool TieneArista(const InstanciaVC& instancia, std::size_t extremo_a, std::size_t extremo_b) {
  const std::vector<Arista>& aristas = instancia.Aristas();
  return std::find(aristas.begin(), aristas.end(), Arista{extremo_a, extremo_b}) != aristas.end() ||
         std::find(aristas.begin(), aristas.end(), Arista{extremo_b, extremo_a}) != aristas.end();
}

}  // namespace

TEST(Reductor3SATaVC, TamanoDelGrafoYCota) {
  const InstanciaVC instancia = Reductor3SATaVC::Reducir(FormulaDeEjemplo());
  const std::size_t n = 3, m = 2;
  EXPECT_EQ(instancia.NumVertices(), 2 * n + 3 * m);
  EXPECT_EQ(instancia.NumAristas(), n + 6 * m);
  EXPECT_EQ(instancia.Cota(), n + 2 * m);
}

TEST(Reductor3SATaVC, VerticesDeVariableEnPosicionesParesEImpares) {
  const InstanciaVC instancia = Reductor3SATaVC::Reducir(FormulaDeEjemplo());
  for (std::size_t i = 0; i < 3; ++i) {
    const Vertice& positivo = instancia.Vertices()[2 * i];
    const Vertice& negativo = instancia.Vertices()[2 * i + 1];
    EXPECT_TRUE(positivo.es_variable);
    EXPECT_FALSE(positivo.indice_clausula.has_value());
    EXPECT_EQ(negativo.nombre, "-" + positivo.nombre);
    EXPECT_TRUE(TieneArista(instancia, 2 * i, 2 * i + 1)) << "falta la arista de x" << i + 1;
  }
}

TEST(Reductor3SATaVC, CadaClausulaEsUnTriangulo) {
  const InstanciaVC instancia = Reductor3SATaVC::Reducir(FormulaDeEjemplo());
  for (std::size_t j = 0; j < 2; ++j) {
    const std::size_t primero = 2 * 3 + 3 * j;
    for (std::size_t k = 0; k < 3; ++k) {
      EXPECT_FALSE(instancia.Vertices()[primero + k].es_variable);
      EXPECT_EQ(instancia.Vertices()[primero + k].indice_clausula, j);
    }
    EXPECT_TRUE(TieneArista(instancia, primero, primero + 1));
    EXPECT_TRUE(TieneArista(instancia, primero, primero + 2));
    EXPECT_TRUE(TieneArista(instancia, primero + 1, primero + 2));
  }
}

TEST(Reductor3SATaVC, AristasDeComunicacionUnenCadaLiteralConSuVariable) {
  const Formula3SAT formula = FormulaDeEjemplo();
  const InstanciaVC instancia = Reductor3SATaVC::Reducir(formula);
  for (std::size_t j = 0; j < formula.NumClausulas(); ++j) {
    for (std::size_t k = 0; k < 3; ++k) {
      const Literal& literal = formula.Clausulas()[j][k];
      const std::size_t vertice_clausula = 2 * 3 + 3 * j + k;
      const std::size_t vertice_variable = 2 * literal.indice_variable + (literal.negado ? 1 : 0);
      EXPECT_TRUE(TieneArista(instancia, vertice_clausula, vertice_variable));
      EXPECT_EQ(instancia.Vertices()[vertice_clausula].nombre,
                instancia.Vertices()[vertice_variable].nombre);
    }
  }
}

TEST(Reductor3SATaVC, LiteralesRepetidosGeneranAristasDistintas) {
  // (x1 ∨ x1 ∨ x1): los tres vértices del triángulo se unen al mismo vértice x1.
  const Formula3SAT formula({"x1"}, {{Literal{0, false}, Literal{0, false}, Literal{0, false}}});
  const InstanciaVC instancia = Reductor3SATaVC::Reducir(formula);
  EXPECT_EQ(instancia.NumVertices(), 5u);
  EXPECT_EQ(instancia.NumAristas(), 7u);
  EXPECT_EQ(instancia.Cota(), 3u);
  for (std::size_t k = 0; k < 3; ++k) {
    EXPECT_TRUE(TieneArista(instancia, 2 + k, 0));
  }
}

TEST(Reductor3SATaVC, UnaVariableSinUsarSoloTieneSuArista) {
  const Formula3SAT formula({"x1", "x2"},
                            {{Literal{0, false}, Literal{0, true}, Literal{0, false}}});
  const InstanciaVC instancia = Reductor3SATaVC::Reducir(formula);
  std::size_t aristas_de_x2 = 0;
  for (const Arista& arista : instancia.Aristas()) {
    if (arista.first == 2 || arista.first == 3 || arista.second == 2 || arista.second == 3) {
      ++aristas_de_x2;
    }
  }
  EXPECT_EQ(aristas_de_x2, 1u);
}
