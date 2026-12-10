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
 * @file test_lector_formula.cc
 * @brief Pruebas unitarias de LectorFormula: lectura y validación de la entrada.
 */

#include <gtest/gtest.h>

#include <string>

#include "errores.h"
#include "formula_3sat.h"
#include "lector_formula.h"

namespace {

/**
 * @brief Construye el texto JSON de una entrada a partir de sus campos.
 * @param variables Contenido de la lista "variables" (sin corchetes).
 * @param clausulas Contenido de la lista "clausulas" (sin corchetes).
 * @return Texto JSON completo con "problema": "3SAT".
 */
std::string EntradaJson(const std::string& variables, const std::string& clausulas) {
  return R"({"problema": "3SAT", "variables": [)" + variables + R"(], "clausulas": [)" +
         clausulas + "]}";
}

}  // namespace

// --- Entradas válidas ---------------------------------------------------------

TEST(LectorFormula, LeeUnaFormulaCorrecta) {
  const Formula3SAT formula = LectorFormula::LeerCadena(
      EntradaJson(R"("x1", "x2", "x3")", R"(["x1", "-x2", "x3"], ["-x1", "x2", "x3"])"));
  ASSERT_EQ(formula.NumVariables(), 3u);
  ASSERT_EQ(formula.NumClausulas(), 2u);
  EXPECT_EQ(formula.Clausulas()[0][1], (Literal{1, true}));
  EXPECT_EQ(formula.Clausulas()[1][0], (Literal{0, true}));
  EXPECT_EQ(formula.Clausulas()[1][2], (Literal{2, false}));
}

TEST(LectorFormula, AceptaLiteralesRepetidosYComplementarios) {
  const Formula3SAT formula =
      LectorFormula::LeerCadena(EntradaJson(R"("x1", "x2")", R"(["x1", "-x1", "x1"])"));
  EXPECT_EQ(formula.Clausulas()[0][0], formula.Clausulas()[0][2]);
  EXPECT_EQ(formula.Clausulas()[0][1], (Literal{0, true}));
}

TEST(LectorFormula, IgnoraLosCamposExtra) {
  const Formula3SAT formula = LectorFormula::LeerCadena(
      R"({"problema": "3SAT", "descripcion": "x", "otro": [1, 2],
          "variables": ["a"], "clausulas": [["a", "a", "-a"]]})");
  EXPECT_EQ(formula.NumVariables(), 1u);
}

TEST(LectorFormula, AdmiteNombresQueNoSonXi) {
  const Formula3SAT formula = LectorFormula::LeerCadena(
      EntradaJson(R"("llueve", "año", "p-q")", R"(["llueve", "-año", "-p-q"])"));
  EXPECT_EQ(formula.Clausulas()[0][2], (Literal{2, true}));
}

TEST(LectorFormula, LeeLosFicherosDeEjemplo) {
  const Formula3SAT formula =
      LectorFormula::LeerFichero(std::string(DIRECTORIO_ENTRADAS) + "/ejemplo-garey-johnson.json");
  EXPECT_EQ(formula.NumVariables(), 4u);
  EXPECT_EQ(formula.NumClausulas(), 2u);
}

// --- JSON y campos ----------------------------------------------------------------

TEST(LectorFormula, RechazaJsonMalFormado) {
  EXPECT_THROW(LectorFormula::LeerCadena("{\"problema\": "), ErrorJsonMalFormado);
  EXPECT_THROW(LectorFormula::LeerCadena(""), ErrorJsonMalFormado);
  EXPECT_THROW(LectorFormula::LeerCadena("[1, 2, 3]"), ErrorJsonMalFormado);
}

TEST(LectorFormula, RechazaClavesRepetidas) {
  EXPECT_THROW(LectorFormula::LeerCadena(
                   R"({"problema": "3SAT", "problema": "3SAT", "variables": ["a"],
                       "clausulas": [["a", "a", "a"]]})"),
               ErrorJsonMalFormado);
}

TEST(LectorFormula, RechazaCamposQueFaltanOConTipoIncorrecto) {
  EXPECT_THROW(LectorFormula::LeerCadena(R"({"variables": ["a"], "clausulas": [["a","a","a"]]})"),
               ErrorCampo);
  EXPECT_THROW(LectorFormula::LeerCadena(R"({"problema": "SAT", "variables": ["a"],
                                            "clausulas": [["a","a","a"]]})"),
               ErrorCampo);
  EXPECT_THROW(LectorFormula::LeerCadena(R"({"problema": "3SAT", "variables": "a",
                                            "clausulas": [["a","a","a"]]})"),
               ErrorCampo);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson("", R"(["a","a","a"])")), ErrorCampo);
  EXPECT_THROW(LectorFormula::LeerCadena(R"({"problema": "3SAT", "variables": ["a"],
                                            "clausulas": {}})"),
               ErrorCampo);
}

// --- Variables ---------------------------------------------------------------------

TEST(LectorFormula, RechazaNombresDeVariableInvalidos) {
  const std::string clausula = R"(["a", "a", "a"])";
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a", 1)", clausula)), ErrorVariable);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a", "")", clausula)), ErrorVariable);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a", "-b")", clausula)), ErrorVariable);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a", "b c")", clausula)), ErrorVariable);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a", "b\tc")", clausula)), ErrorVariable);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a", "a")", clausula)), ErrorVariable);
}

// --- Literales ----------------------------------------------------------------------

TEST(LectorFormula, RechazaSaltosDeLineaEnNombreVariable) {
  const std::string clausula = R"(["a", "a", "a"])";

  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a", "b\nc")", clausula)),
               ErrorVariable);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a", "b\rc")", clausula)),
               ErrorVariable);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a", "b\u000bc")", clausula)),
               ErrorVariable);
}

// --- Cláusulas y literales -----------------------------------------------------------

TEST(LectorFormula, RechazaClausulasInvalidas) {
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a")", "")), ErrorClausula);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a")", R"("a")")), ErrorClausula);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a")", R"(["a", "a"])")), ErrorClausula);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a")", R"(["a", "a", "a", "a"])")),
               ErrorClausula);
}

TEST(LectorFormula, RechazaLiteralesInvalidos) {
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a")", R"(["a", 1, "a"])")),
               ErrorClausula);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a")", R"(["a", "", "a"])")),
               ErrorClausula);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a")", R"(["a", "-", "a"])")),
               ErrorClausula);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a")", R"(["a", "--a", "a"])")),
               ErrorClausula);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("a")", R"(["a", "b", "a"])")),
               ErrorClausula);
}

TEST(LectorFormula, TodosLosErroresDeFormatoDerivanDeErrorFormato) {
  // main.cc captura ErrorFormato: cualquier error de la entrada debe llegar ahí.
  EXPECT_THROW(LectorFormula::LeerCadena("no es json"), ErrorFormato);
  EXPECT_THROW(LectorFormula::LeerCadena(EntradaJson(R"("")", "")), ErrorFormato);
}

// --- Ficheros ---------------------------------------------------------------------

TEST(LectorFormula, RechazaFicherosInexistentesOCarpetas) {
  EXPECT_THROW(LectorFormula::LeerFichero(std::string(DIRECTORIO_ENTRADAS) + "/no_existe.json"),
               ErrorFichero);
  EXPECT_THROW(LectorFormula::LeerFichero(DIRECTORIO_ENTRADAS), ErrorFichero);
}

// --- Problemas de formato -------------------------------------------------------------
TEST(LectorFormula, RechazaContenidoDespuesDelObjetoJson) {
  EXPECT_THROW(
      LectorFormula::LeerCadena(
          R"({"problema":"3SAT","variables":["a"],"clausulas":[["a","a","a"]]} texto)"),
      ErrorJsonMalFormado);
}