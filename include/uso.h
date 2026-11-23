/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 10/11/2026
 * @file uso.h
 * @brief Procesamiento de los argumentos de la línea de comandos y mensajes
 * de uso y ayuda del programa.
 */

#ifndef USO_H_
#define USO_H_

#include <ostream>
#include <string>

/** @brief Resultado de procesar la línea de comandos. */
struct Argumentos {
  bool mostrar_ayuda = false;  ///< Se ha pedido -h o --help.
  std::string ruta_entrada;    ///< Fichero JSON con la instancia de 3SAT.
  std::string ruta_salida;     ///< Fichero JSON donde se escribe la instancia de VC.
};

/**
 * @brief Interpreta los argumentos recibidos por main. Si alguno es -h o
 * --help, se pide la ayuda y se ignora el resto.
 * @param argc Número de argumentos, incluido el nombre del programa.
 * @param argv Argumentos de la línea de comandos.
 * @return Argumentos interpretados.
 * @throw ErrorArgumentos Si no se pide ayuda y el número de argumentos no es
 * 2, o si la entrada y la salida corresponden al mismo fichero.
 */
Argumentos ProcesarArgumentos(int argc, char* argv[]);

/**
 * @brief Muestra la línea de uso abreviada, para acompañar a un error.
 * @param flujo_salida Flujo en el que se escribe (normalmente std::cerr).
 * @param nombre_programa Nombre con el que se ha invocado el programa.
 */
void MostrarUso(std::ostream& flujo_salida, const std::string& nombre_programa);

/**
 * @brief Muestra la ayuda completa del programa.
 * @param flujo_salida Flujo en el que se escribe (normalmente std::cout).
 * @param nombre_programa Nombre con el que se ha invocado el programa.
 */
void MostrarAyuda(std::ostream& flujo_salida, const std::string& nombre_programa);

#endif  // USO_H_