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
 * @file test_uso.cc
 * @brief Pruebas unitarias de ProcesarArgumentos y de los mensajes de uso y ayuda.
 */

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>
#include <filesystem>
#include <system_error>

#include "errores.h"
#include "uso.h"

namespace {

/**
 * @brief Llama a ProcesarArgumentos con una lista de argumentos como la de main.
 * @param argumentos_texto Argumentos, empezando por el nombre del programa.
 * @return Lo que devuelve ProcesarArgumentos.
 */
Argumentos Procesar(std::vector<std::string> argumentos_texto) {
  std::vector<char*> argv;
  for (std::string& argumento : argumentos_texto) {
    argv.push_back(argumento.data());
  }
  return ProcesarArgumentos(static_cast<int>(argv.size()), argv.data());
}

}  // namespace

TEST(ProcesarArgumentos, GuardaLasRutasDeEntradaYSalida) {
  const Argumentos argumentos = Procesar({"reduccion", "entrada.json", "salida.json"});
  EXPECT_FALSE(argumentos.mostrar_ayuda);
  EXPECT_EQ(argumentos.ruta_entrada, "entrada.json");
  EXPECT_EQ(argumentos.ruta_salida, "salida.json");
}

TEST(ProcesarArgumentos, LaAyudaTienePrioridad) {
  EXPECT_TRUE(Procesar({"reduccion", "-h"}).mostrar_ayuda);
  EXPECT_TRUE(Procesar({"reduccion", "--help"}).mostrar_ayuda);
  EXPECT_TRUE(Procesar({"reduccion", "a", "b", "c", "--help"}).mostrar_ayuda);
}

TEST(ProcesarArgumentos, ExigeExactamenteDosArgumentos) {
  EXPECT_THROW(Procesar({"reduccion"}), ErrorArgumentos);
  EXPECT_THROW(Procesar({"reduccion", "a.json"}), ErrorArgumentos);
  EXPECT_THROW(Procesar({"reduccion", "a.json", "b.json", "c.json"}), ErrorArgumentos);
}

TEST(ProcesarArgumentos, RechazaEntradaYSalidaIguales) {
  const std::string ruta = std::string(DIRECTORIO_ENTRADAS) + "/ejemplo-correcto.json";
  const std::string misma_ruta = std::string(DIRECTORIO_ENTRADAS) + "/./ejemplo-correcto.json";
  EXPECT_THROW(Procesar({"reduccion", ruta, misma_ruta}), ErrorArgumentos);
}

TEST(MostrarUso, IncluyeElNombreDelPrograma) {
  std::ostringstream flujo_salida;
  MostrarUso(flujo_salida, "./reduccion");
  EXPECT_NE(flujo_salida.str().find("Uso: ./reduccion"), std::string::npos);
}

TEST(MostrarAyuda, ExplicaLaSobrescritura) {
  std::ostringstream flujo_salida;
  MostrarAyuda(flujo_salida, "./reduccion");
  EXPECT_NE(flujo_salida.str().find("Uso:"), std::string::npos);
  EXPECT_NE(flujo_salida.str().find("sobrescribe"), std::string::npos);
}

TEST(ProcesarArgumentos, RechazaEntradaYSalidaIgualesMedianteEnlaceSimbolico) {
  const std::string entrada =
      std::string(DIRECTORIO_ENTRADAS) + "/ejemplo-correcto.json";
  const std::string enlace =
      std::string(DIRECTORIO_SALIDAS_PRUEBAS) + "/entrada-simbolica.json";

  std::error_code error;
  std::filesystem::remove(enlace, error);
  std::filesystem::create_symlink(entrada, enlace);

  EXPECT_THROW(Procesar({"reduccion", entrada, enlace}), ErrorArgumentos);

  std::filesystem::remove(enlace, error);
}
