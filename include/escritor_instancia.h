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
 * @file escritor_instancia.h
 * @brief Definición de la clase EscritorInstancia, que escribe una instancia
 * de Vertex Cover en JSON según docs/formato.md.
 */

#ifndef ESCRITOR_INSTANCIA_H_
#define ESCRITOR_INSTANCIA_H_

#include <string>

#include "instancia_vc.h"

/**
 * @brief Escritura de instancias de Vertex Cover en formato JSON.
 *
 * No guarda estado, por lo que sus métodos son estáticos. El detalle de
 * nlohmann/json queda oculto en el .cc.
 */
class EscritorInstancia {
 public:
  /**
   * @brief Convierte la instancia en el texto JSON de docs/formato.md, con un
   * vértice y una arista por línea. Pensado también para las pruebas.
   * @param instancia Instancia de Vertex Cover.
   * @return Texto JSON de la instancia, terminado en salto de línea.
   */
  static std::string ATexto(const InstanciaVC& instancia);

  /**
   * @brief Escribe la instancia en un fichero.
   *
   * Se escribe primero en un fichero temporal junto al destino y después se
   * renombra: si algo falla, no queda un fichero de salida a medias.
   * @param instancia Instancia de Vertex Cover.
   * @param ruta_salida Ruta del fichero JSON de salida.
   * @return true si el fichero ya existía y se ha sobrescrito.
   * @throw ErrorFichero Si la ruta es una carpeta o el fichero no se puede
   * escribir.
   */
  static bool Escribir(const InstanciaVC& instancia, const std::string& ruta_salida);
};

#endif  // ESCRITOR_INSTANCIA_H_