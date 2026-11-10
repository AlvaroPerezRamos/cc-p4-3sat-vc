/** 
 * @date-creation = 10-11-2026
 * @date-last-modification = -
 * @brief Este fichero contiene la defición de la clase ErrorFormato, 
 *        muestra un error de formato en la entrada del programa.
 */

#ifndef ERRORES_HPP
#define ERRORES_HPP

#include <stdexcept>

class ErrorFormato : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

#endif // ERRORES_HPP