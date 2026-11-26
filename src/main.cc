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
 * instancia de 3SAT, la reduce a Vertex Cover, escribe el resultado y
 * gestiona todos los errores.
 */

#include <exception>
#include <iostream>
#include <string>

#include "../include/errores.h"
#include "../include/escritor_instancia.h"
#include "../include/formula_3sat.h"
#include "../include/instancia_vc.h"
#include "../include/lector_formula.h"
#include "../include/reductor_3sat_a_vc.h"
#include "../include/uso.h"

int main(int argc, char* argv[]) {
  const std::string nombre_programa = argc > 0 ? argv[0] : "reduccion";
  try {
    const Argumentos argumentos = ProcesarArgumentos(argc, argv);
    if (argumentos.mostrar_ayuda) {
      MostrarAyuda(std::cout, nombre_programa);
      return 0;
    }
    const Formula3SAT formula = LectorFormula::LeerFichero(argumentos.ruta_entrada);
    const InstanciaVC instancia = Reductor3SATaVC::Reducir(formula);
    const bool sobrescrito = EscritorInstancia::Escribir(instancia, argumentos.ruta_salida);
    if (sobrescrito) {
      std::cerr << "Aviso: el fichero \"" << argumentos.ruta_salida
                << "\" ya existía y se ha sobrescrito\n";
    }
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
  } catch (const ErrorInstancia& error_instancia) {
    // No debería ocurrir nunca: indica un error en la reducción, no en la entrada.
    std::cerr << "Error interno: " << error_instancia.what() << "\n";
    return 1;
  } catch (const std::exception& error_inesperado) {
    // Cualquier fallo no previsto: se informa en vez de abortar sin mensaje.
    std::cerr << "Error inesperado: " << error_inesperado.what() << "\n";
    return 1;
  }
  return 0;
}