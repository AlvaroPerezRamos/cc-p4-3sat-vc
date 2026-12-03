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
 * @file test_formula_3sat.cc
 * @brief Pruebas unitarias de Formula3SAT y Literal.
 */

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "errores.h"
#include "formula_3sat.h"

namespace {

/**
 * @brief Fórmula (x1 ∨ ¬x2 ∨ x3) ∧ (¬x1 ∨ x2 ∨ x3), la de ejemplo-correcto.json.
 * @return La fórmula construida directamente, sin pasar por el lector.
 */
Formula3SAT FormulaDeEjemplo() {
  return Formula3SAT({"x1", "x2", "x3"},
                     {{Literal{0, false}, Literal{1, true}, Literal{2, false}},
                      {Literal{0, true}, Literal{1, false}, Literal{2, false}}});
}

}  // namespace

TEST(Formula3SAT, GuardaVariablesYClausulas) {
  const Formula3SAT formula = FormulaDeEjemplo();
  EXPECT_EQ(formula.NumVariables(), 3u);
  EXPECT_EQ(formula.NumClausulas(), 2u);
  EXPECT_EQ(formula.NombreVariable(1), "x2");
  EXPECT_EQ(formula.NombresVariables(), (std::vector<std::string>{"x1", "x2", "x3"}));
  EXPECT_EQ(formula.Clausulas()[1][0], (Literal{0, true}));
}

TEST(Formula3SAT, LiteralATextoAnadeElGuionSoloSiEstaNegado) {
  const Formula3SAT formula = FormulaDeEjemplo();
  EXPECT_EQ(formula.LiteralATexto(Literal{1, false}), "x2");
  EXPECT_EQ(formula.LiteralATexto(Literal{1, true}), "-x2");
}

TEST(Formula3SAT, RechazaUnLiteralConVariableFueraDeRango) {
  // El lector ya lo impide, pero la clase protege su invariante por sí misma.
  EXPECT_THROW(Formula3SAT({"x1"}, {{Literal{0, false}, Literal{1, false}, Literal{0, true}}}),
               ErrorClausula);
}

TEST(Formula3SAT, NombreVariableFueraDeRangoLanzaExcepcion) {
  const Formula3SAT formula = FormulaDeEjemplo();
  EXPECT_THROW(formula.NombreVariable(3), std::out_of_range);
}

TEST(Literal, DosLiteralesSonIgualesSiCoincidenVariableYSigno) {
  EXPECT_EQ((Literal{2, true}), (Literal{2, true}));
  EXPECT_FALSE((Literal{2, true}) == (Literal{2, false}));
  EXPECT_FALSE((Literal{2, true}) == (Literal{1, true}));
}
