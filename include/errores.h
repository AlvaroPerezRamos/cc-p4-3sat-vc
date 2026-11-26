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
 * @file errores.h
 * @brief Jerarquía de excepciones del programa. Todas derivan de Error, de
 * modo que main puede capturarlas con un único catch o distinguir el tipo
 * concreto de fallo. Las reglas que da lugar a cada ErrorFormato están
 * descritas en docs/formato.md.
 */

#ifndef ERRORES_H_
#define ERRORES_H_

#include <stdexcept>
#include <string>

/** @brief Clase base de todas las excepciones propias del programa. */
class Error : public std::exception {
 public:
  /**
   * @brief Constructor.
   * @param mensaje Descripción del error que devolverá what().
   */
  explicit Error(const std::string& mensaje) : mensaje_(mensaje) {}

  /** @brief Destructor. */
  ~Error() override = default;

  /**
   * @brief Devuelve la descripción del error.
   * @return Descripción del error.
   */
  const char* what() const noexcept override { return mensaje_.c_str(); }

 private:
  std::string mensaje_;
};

// =============================================================================
// Errores de la línea de comandos
// =============================================================================

/**
 * @brief Argumentos de la línea de comandos incorrectos: número distinto de
 * 2, o entrada y salida que corresponden al mismo fichero.
 */
class ErrorArgumentos : public Error {
 public:
  /**
   * @brief Constructor.
   * @param mensaje Descripción del error.
   */
  explicit ErrorArgumentos(const std::string& mensaje) : Error(mensaje) {}
};

// =============================================================================
// Errores de fichero
// =============================================================================

/**
 * @brief El fichero de entrada no existe, no es un fichero regular (por
 * ejemplo, es una carpeta) o no se puede abrir; o el fichero de salida no se
 * puede escribir.
 */
class ErrorFichero : public Error {
 public:
  /**
   * @brief Constructor.
   * @param mensaje Descripción del error.
   */
  explicit ErrorFichero(const std::string& mensaje) : Error(mensaje) {}
};

// =============================================================================
// Errores de formato de la instancia de 3SAT
// =============================================================================

/**
 * @brief Clase base de los errores de contenido de la entrada: no es un JSON
 * bien formado o no cumple las reglas de docs/formato.md.
 */
class ErrorFormato : public Error {
 public:
  /**
   * @brief Constructor.
   * @param mensaje Descripción del error.
   */
  explicit ErrorFormato(const std::string& mensaje) : Error(mensaje) {}
};

/**
 * @brief El texto no es un JSON bien formado, su raíz no es un objeto o algún
 * objeto contiene una clave repetida.
 */
class ErrorJsonMalFormado : public ErrorFormato {
 public:
  /**
   * @brief Constructor.
   * @param mensaje Descripción del error.
   */
  explicit ErrorJsonMalFormado(const std::string& mensaje) : ErrorFormato(mensaje) {}
};

/**
 * @brief Falta un campo obligatorio ("problema", "variables", "clausulas"),
 * tiene un tipo incorrecto o "problema" no vale "3SAT".
 */
class ErrorCampo : public ErrorFormato {
 public:
  /**
   * @brief Constructor.
   * @param mensaje Descripción del error.
   */
  explicit ErrorCampo(const std::string& mensaje) : ErrorFormato(mensaje) {}
};

/**
 * @brief Un nombre de variable no es válido: vacío, empieza por '-', contiene
 * espacios en blanco o está repetido.
 */
class ErrorVariable : public ErrorFormato {
 public:
  /**
   * @brief Constructor.
   * @param mensaje Descripción del error.
   */
  explicit ErrorVariable(const std::string& mensaje) : ErrorFormato(mensaje) {}
};

/**
 * @brief Una cláusula no es válida: no hay cláusulas, no tiene exactamente 3
 * literales o alguno de sus literales es vacío o usa una variable no declarada.
 */
class ErrorClausula : public ErrorFormato {
 public:
  /**
   * @brief Constructor.
   * @param mensaje Descripción del error.
   */
  explicit ErrorClausula(const std::string& mensaje) : ErrorFormato(mensaje) {}
};

// =============================================================================
// Errores internos
// =============================================================================

/**
 * @brief La instancia de Vertex Cover construida no es válida: una arista
 * fuera de rango o que une un vértice consigo mismo, una numeración de
 * vértices incorrecta o una cota fuera de [1, |V|]. Indica un error de
 * programación en la reducción, no un fallo de la entrada.
 */
class ErrorInstancia : public Error {
 public:
  /**
   * @brief Constructor.
   * @param mensaje Descripción del error.
   */
  explicit ErrorInstancia(const std::string& mensaje) : Error(mensaje) {}
};

#endif  // ERRORES_H_