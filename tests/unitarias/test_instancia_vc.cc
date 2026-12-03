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
 * @file test_instancia_vc.cc
 * @brief Pruebas unitarias de InstanciaVC: invariantes del grafo.
 */

#include <gtest/gtest.h>

#include <optional>
#include <vector>

#include "errores.h"
#include "instancia_vc.h"

namespace {

/**
 * @brief Crea vértices de variable con índices consecutivos desde 0.
 * @param numero_vertices Número de vértices que se crean.
 * @return Vértices válidos para construir una InstanciaVC.
 */
std::vector<Vertice> VerticesConsecutivos(std::size_t numero_vertices) {
  std::vector<Vertice> vertices;
  for (std::size_t indice_vertice = 0; indice_vertice < numero_vertices; ++indice_vertice) {
    vertices.push_back({indice_vertice, "v", true, std::nullopt});
  }
  return vertices;
}

}  // namespace

TEST(InstanciaVC, GuardaVerticesAristasYCota) {
  const InstanciaVC instancia(VerticesConsecutivos(3), {{0, 1}, {1, 2}}, 2);
  EXPECT_EQ(instancia.NumVertices(), 3u);
  EXPECT_EQ(instancia.NumAristas(), 2u);
  EXPECT_EQ(instancia.Aristas()[1], (Arista{1, 2}));
  EXPECT_EQ(instancia.Vertices()[2].indice_vertice, 2u);
  EXPECT_EQ(instancia.Cota(), 2u);
}

TEST(InstanciaVC, AdmiteUnGrafoSinAristas) {
  EXPECT_NO_THROW(InstanciaVC(VerticesConsecutivos(1), {}, 1));
}

TEST(InstanciaVC, RechazaIndicesNoConsecutivos) {
  std::vector<Vertice> vertices = VerticesConsecutivos(3);
  vertices[1].indice_vertice = 5;
  EXPECT_THROW(InstanciaVC(vertices, {}, 1), ErrorInstancia);
}

TEST(InstanciaVC, RechazaAristasFueraDeRango) {
  EXPECT_THROW(InstanciaVC(VerticesConsecutivos(3), {{0, 3}}, 1), ErrorInstancia);
  EXPECT_THROW(InstanciaVC(VerticesConsecutivos(3), {{7, 0}}, 1), ErrorInstancia);
}

TEST(InstanciaVC, RechazaBucles) {
  EXPECT_THROW(InstanciaVC(VerticesConsecutivos(3), {{1, 1}}, 1), ErrorInstancia);
}

TEST(InstanciaVC, LaCotaDebeEstarEntreUnoYElNumeroDeVertices) {
  EXPECT_THROW(InstanciaVC(VerticesConsecutivos(3), {}, 0), ErrorInstancia);
  EXPECT_THROW(InstanciaVC(VerticesConsecutivos(3), {}, 4), ErrorInstancia);
  EXPECT_NO_THROW(InstanciaVC(VerticesConsecutivos(3), {}, 3));
}
