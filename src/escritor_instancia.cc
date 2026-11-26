/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 26/11/2026
 * @file escritor_instancia.cc
 * @brief Implementación de la clase EscritorInstancia.
 */

#include "../include/escritor_instancia.h"

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>

#include <nlohmann/json.hpp>

#include "../include/errores.h"

// ordered_json conserva el orden de inserción de las claves, de modo que cada
// vértice se escribe como en docs/formato.md: id, tipo, clausula, literal.
using JsonOrdenado = nlohmann::ordered_json;

namespace {

/**
 * @brief Convierte un vértice en su objeto JSON.
 * @param vertice Vértice que se convierte.
 * @return Objeto con id, tipo, cláusula de origen (si la tiene) y literal.
 */
JsonOrdenado VerticeAJson(const Vertice& vertice) {
  JsonOrdenado objeto_vertice;
  objeto_vertice["id"] = vertice.indice_vertice;
  objeto_vertice["tipo"] = vertice.es_variable ? "variable" : "clausula";
  if (vertice.indice_clausula.has_value()) {
    objeto_vertice["clausula"] = *vertice.indice_clausula;
  }
  objeto_vertice["literal"] = vertice.nombre;
  return objeto_vertice;
}

}  // namespace

std::string EscritorInstancia::ATexto(const InstanciaVC& instancia) {
  // Se compone el texto a mano para escribir un vértice y una arista por
  // línea: el volcado estándar de la librería pondría cada número de cada
  // arista en una línea distinta y el fichero sería ilegible.
  std::ostringstream texto_json;
  texto_json << "{\n"
             << "  \"problema\": \"VERTEX_COVER\",\n"
             << "  \"B\": " << instancia.Cota() << ",\n"
             << "  \"vertices\": [\n";
  const std::vector<Vertice>& vertices = instancia.Vertices();
  for (std::size_t posicion = 0; posicion < vertices.size(); ++posicion) {
    texto_json << "    " << VerticeAJson(vertices[posicion]).dump()
               << (posicion + 1 < vertices.size() ? "," : "") << "\n";
  }
  texto_json << "  ],\n"
             << "  \"aristas\": [\n";
  const std::vector<Arista>& aristas = instancia.Aristas();
  for (std::size_t posicion = 0; posicion < aristas.size(); ++posicion) {
    texto_json << "    [" << aristas[posicion].first << ", " << aristas[posicion].second << "]"
               << (posicion + 1 < aristas.size() ? "," : "") << "\n";
  }
  texto_json << "  ]\n"
             << "}\n";
  return texto_json.str();
}

bool EscritorInstancia::Escribir(const InstanciaVC& instancia, const std::string& ruta_salida) {
  std::error_code codigo_error;
  if (std::filesystem::is_directory(ruta_salida, codigo_error)) {
    throw ErrorFichero("\"" + ruta_salida + "\" es una carpeta, no un fichero");
  }
  const bool ya_existia = std::filesystem::exists(ruta_salida, codigo_error);

  // Escritura en un temporal y renombrado: si falla cualquier paso, se borra
  // el temporal y el destino queda como estaba (o sin crear).
  const std::string ruta_temporal = ruta_salida + ".tmp";
  {
    std::ofstream fichero_temporal(ruta_temporal);
    if (!fichero_temporal) {
      throw ErrorFichero("No se puede crear el fichero de salida \"" + ruta_salida +
                         "\" (¿existe la carpeta y hay permiso de escritura?)");
    }
    fichero_temporal << ATexto(instancia);
    fichero_temporal.close();
    if (!fichero_temporal) {
      std::filesystem::remove(ruta_temporal, codigo_error);
      throw ErrorFichero("Error al escribir el fichero de salida \"" + ruta_salida + "\"");
    }
  }
  std::filesystem::rename(ruta_temporal, ruta_salida, codigo_error);
  if (codigo_error) {
    std::filesystem::remove(ruta_temporal, codigo_error);
    throw ErrorFichero("No se puede escribir el fichero de salida \"" + ruta_salida + "\"");
  }
  return ya_existia;
}