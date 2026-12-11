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
 * @file test_escritor_instancia.cc
 * @brief Pruebas unitarias de EscritorInstancia: formato y escritura de la salida.
 */

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#include <nlohmann/json.hpp>

#include "errores.h"
#include "escritor_instancia.h"
#include "formula_3sat.h"
#include "reductor_3sat_a_vc.h"

namespace {

/**
 * @brief Instancia de la fórmula (x1 ∨ x1 ∨ ¬x1): 5 vértices, 7 aristas y B = 3.
 * @return La instancia generada por la reducción.
 */
InstanciaVC InstanciaPequena() {
  const Formula3SAT formula({"x1"}, {{Literal{0, false}, Literal{0, false}, Literal{0, true}}});
  return Reductor3SATaVC::Reducir(formula);
}

/**
 * @brief Lee un fichero de texto completo.
 * @param ruta_fichero Ruta del fichero.
 * @return Contenido del fichero.
 */
std::string LeerTexto(const std::string& ruta_fichero) {
  std::ifstream fichero(ruta_fichero);
  std::ostringstream contenido;
  contenido << fichero.rdbuf();
  return contenido.str();
}

}  // namespace

TEST(EscritorInstancia, ATextoEsUnJsonConElFormatoAcordado) {
  const nlohmann::json salida = nlohmann::json::parse(EscritorInstancia::ATexto(InstanciaPequena()));
  EXPECT_EQ(salida["problema"], "VERTEX_COVER");
  EXPECT_EQ(salida["B"], 3);
  ASSERT_EQ(salida["vertices"].size(), 5u);
  EXPECT_EQ(salida["aristas"].size(), 7u);
  EXPECT_EQ(salida["vertices"][1]["literal"], "-x1");
  EXPECT_EQ(salida["vertices"][1]["tipo"], "variable");
  EXPECT_FALSE(salida["vertices"][1].contains("clausula"));
  EXPECT_EQ(salida["vertices"][4]["tipo"], "clausula");
  EXPECT_EQ(salida["vertices"][4]["clausula"], 0);
}

TEST(EscritorInstancia, ATextoEscribeUnVerticeYUnaAristaPorLinea) {
  const std::string texto = EscritorInstancia::ATexto(InstanciaPequena());
  EXPECT_NE(texto.find("\n    {\"id\":0,\"tipo\":\"variable\",\"literal\":\"x1\"},\n"),
            std::string::npos);
  EXPECT_NE(texto.find("\n    [0, 1],\n"), std::string::npos);
}

TEST(EscritorInstancia, EscribirIndicaSiElFicheroYaExistia) {
  const std::string ruta_salida = std::string(DIRECTORIO_SALIDAS_PRUEBAS) + "/unitaria_escritor.json";
  std::filesystem::remove(ruta_salida);
  // Fuerza la sobrescritura de un fichero previo más largo que el JSON generado.
  EXPECT_FALSE(EscritorInstancia::Escribir(InstanciaPequena(), ruta_salida));
  {
    std::ofstream fichero(ruta_salida, std::ios::trunc);
    fichero << std::string(4096, 'x');
  }
  EXPECT_TRUE(EscritorInstancia::Escribir(InstanciaPequena(), ruta_salida));
  EXPECT_EQ(LeerTexto(ruta_salida), EscritorInstancia::ATexto(InstanciaPequena()));
  // La escritura pasa por un temporal que después se renombra: no debe quedar.
  EXPECT_FALSE(std::filesystem::exists(ruta_salida + ".tmp"));
}

TEST(EscritorInstancia, EscribirRechazaCarpetasYRutasImposibles) {
  EXPECT_THROW(EscritorInstancia::Escribir(InstanciaPequena(), DIRECTORIO_SALIDAS_PRUEBAS),
               ErrorFichero);
  EXPECT_THROW(EscritorInstancia::Escribir(
                   InstanciaPequena(),
                   std::string(DIRECTORIO_SALIDAS_PRUEBAS) + "/no_existe/salida.json"),
               ErrorFichero);
}

TEST(EscritorInstancia, ErrorAlCrearTemporalConservaSalidaExistente) {
  const std::string ruta_salida =
      std::string(DIRECTORIO_SALIDAS_PRUEBAS) + "/unitaria_salida_original.json";
  const std::string ruta_temporal = ruta_salida + ".tmp";

  std::error_code error;
  std::filesystem::remove(ruta_salida, error);
  std::filesystem::remove(ruta_temporal, error);

  {
    std::ofstream salida(ruta_salida);
    ASSERT_TRUE(salida);
    salida << "contenido original\n";
  }

  ASSERT_TRUE(std::filesystem::create_directory(ruta_temporal));

  EXPECT_THROW(EscritorInstancia::Escribir(InstanciaPequena(), ruta_salida), ErrorFichero);
  EXPECT_EQ(LeerTexto(ruta_salida), "contenido original\n");

  EXPECT_TRUE(std::filesystem::remove(ruta_temporal));
  EXPECT_TRUE(std::filesystem::remove(ruta_salida));
}
