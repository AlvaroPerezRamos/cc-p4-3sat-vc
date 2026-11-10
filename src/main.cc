/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Complejidad Computacional
 * Curso: 4º
 * Práctica 4: Reducción polinomial de 3SAT a Vertex Cover
 *
 * @author Lucas de Vera Gil - alu0101550145@ull.edu.es
 * @author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
 * @date 10/11/2026
 * @file main.cc
 * @brief Punto de entrada del programa: procesa los argumentos, lee la
 * instancia de 3SAT y gestiona todos los errores.
 *
 * Estado actual: solo está implementada la lectura. La fórmula leída se
 * muestra por pantalla; la reducción (rol E) y la escritura (rol D) están
 * pendientes.
 */

#include <cstddef>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "../include/errores.h"
#include "../include/formula_3sat.h"
#include "../include/lector_formula.h"
#include "../include/uso.h"

namespace {

/**
 * @brief Muestra la fórmula leída. Provisional, hasta que exista la escritura.
 * @param flujo_salida Flujo en el que se escribe.
 * @param formula Fórmula que se muestra.
 */
void MostrarFormula(std::ostream& flujo_salida, const Formula3SAT& formula) {
  flujo_salida << "Variables (" << formula.NumVariables() << "):";
  for (const std::string& nombre_variable : formula.NombresVariables()) {
    flujo_salida << ' ' << nombre_variable;
  }
  flujo_salida << "\n\nCláusulas (" << formula.NumClausulas() << "):\n";
  const std::vector<Clausula>& clausulas = formula.Clausulas();
  for (std::size_t indice_clausula = 0; indice_clausula < clausulas.size(); ++indice_clausula) {
    const Clausula& clausula = clausulas[indice_clausula];
    flujo_salida << "  " << indice_clausula << ": (" << formula.LiteralATexto(clausula[0])
                 << " v " << formula.LiteralATexto(clausula[1]) << " v "
                 << formula.LiteralATexto(clausula[2]) << ")\n";
  }
}

}  // namespace

int main(int argc, char* argv[]) {
  const std::string nombre_programa = argc > 0 ? argv[0] : "reduccion";
  try {
    const Argumentos argumentos = ProcesarArgumentos(argc, argv);
    if (argumentos.mostrar_ayuda) {
      MostrarAyuda(std::cout, nombre_programa);
      return 0;
    }
    const Formula3SAT formula = LectorFormula::LeerFichero(argumentos.ruta_entrada);
    MostrarFormula(std::cout, formula);
    // TODO(rol E): const InstanciaVC instancia = Reductor3SATaVC::Reducir(formula);
    // TODO(rol D): EscritorInstancia::Escribir(instancia, formula, argumentos.ruta_salida);
  } catch (const ErrorArgumentos& error_argumentos) {
    std::cerr << "Error: " << error_argumentos.what() << "\n";
    MostrarUso(std::cerr, nombre_programa);
    return 1;
  } catch (const ErrorFichero& error_fichero) {
    std::cerr << "Error de fichero: " << error_fichero.what() << "\n";
    return 1;
  } catch (const ErrorFormato& error_formato) {
    std::cerr << "Error de formato: " << error_formato.what() << "\n";
    return 1;
  } catch (const std::exception& error_inesperado) {
    // Cualquier fallo no previsto: se informa en vez de abortar sin mensaje.
    std::cerr << "Error inesperado: " << error_inesperado.what() << "\n";
    return 1;
  }
  return 0;
}