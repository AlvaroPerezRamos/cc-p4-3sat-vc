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
 * @file instancia_vc.cc
 * @brief Implementación de la clase InstanciaVC.
 */

#include "../include/instancia_vc.h"

#include <string>
#include <utility>

#include "../include/errores.h"

InstanciaVC::InstanciaVC(std::vector<Vertice> vertices, std::vector<Arista> aristas,
                         std::size_t cota)
    : vertices_(std::move(vertices)), aristas_(std::move(aristas)), cota_(cota) {
  // Invariantes de la clase. Si alguna falla, el error está en la reducción,
  // no en la entrada: por eso se lanza ErrorInstancia y no ErrorFormato.
  for (std::size_t posicion = 0; posicion < vertices_.size(); ++posicion) {
    if (vertices_[posicion].indice_vertice != posicion) {
      throw ErrorInstancia("El vértice de la posición " + std::to_string(posicion) +
                           " tiene el índice " +
                           std::to_string(vertices_[posicion].indice_vertice));
    }
  }
  for (const Arista& arista : aristas_) {
    if (arista.first >= vertices_.size() || arista.second >= vertices_.size()) {
      throw ErrorInstancia("Arista [" + std::to_string(arista.first) + ", " +
                           std::to_string(arista.second) + "] fuera de rango");
    }
    if (arista.first == arista.second) {
      throw ErrorInstancia("Arista [" + std::to_string(arista.first) + ", " +
                           std::to_string(arista.second) + "] une un vértice consigo mismo");
    }
  }
  // Definición de Vertex Cover: B es un entero positivo y B <= |V|.
  if (cota_ == 0 || cota_ > vertices_.size()) {
    throw ErrorInstancia("La cota " + std::to_string(cota_) + " no está en [1, " +
                         std::to_string(vertices_.size()) + "]");
  }
}

std::size_t InstanciaVC::NumVertices() const {
  return vertices_.size();
}

std::size_t InstanciaVC::NumAristas() const {
  return aristas_.size();
}

const std::vector<Vertice>& InstanciaVC::Vertices() const {
  return vertices_;
}

const std::vector<Arista>& InstanciaVC::Aristas() const {
  return aristas_;
}

std::size_t InstanciaVC::Cota() const {
  return cota_;
}