# Diseño del programa

> Documento del rol D. Refleja el código de `main`; cualquier cambio en las
> clases se actualiza aquí mediante PR. Las partes marcadas como
> **pendientes** aún no están acordadas entre D y E.

## Visión general

El programa sigue tres fases independientes, cada una a cargo de un módulo:

1. **Lectura** (`LectorFormula`): lee el JSON de entrada, lo valida según
   [`formato.md`](formato.md) y construye una `Formula3SAT`.
2. **Reducción** (`Reductor3SATaVC`, pendiente): transforma la `Formula3SAT`
   en una `InstanciaVC` aplicando la construcción de Garey y Johnson.
3. **Escritura** (`EscritorInstancia`, pendiente): convierte la `InstanciaVC`
   en el JSON de salida.

`main` solo coordina las fases: procesa los argumentos (módulo `uso`), llama
a cada fase y captura todas las excepciones en un único punto.

## Diagrama de clases

```mermaid
classDiagram
  direction LR

  class Literal {
    <<struct>>
    +size_t indice_variable
    +bool negado
    +operator==(Literal otro_literal) bool
  }

  class Clausula {
    <<alias>>
    array~Literal~ de tamaño 3
  }

  class Formula3SAT {
    -vector~string~ nombres_variables_
    -vector~Clausula~ clausulas_
    +Formula3SAT(vector~string~ nombres_variables, vector~Clausula~ clausulas)
    +NumVariables() size_t
    +NumClausulas() size_t
    +NombreVariable(size_t indice_variable) string
    +NombresVariables() vector~string~
    +Clausulas() vector~Clausula~
    +LiteralATexto(Literal literal) string
  }

  class LectorFormula {
    +LeerFichero(string ruta_fichero)$ Formula3SAT
    +LeerCadena(string texto_json)$ Formula3SAT
  }

  class Argumentos {
    <<struct>>
    +bool mostrar_ayuda
    +string ruta_entrada
    +string ruta_salida
  }

  class Uso {
    <<funciones libres>>
    +ProcesarArgumentos(int argc, char* argv[])$ Argumentos
    +MostrarUso(ostream flujo_salida, string nombre_programa)$ void
    +MostrarAyuda(ostream flujo_salida, string nombre_programa)$ void
  }

  class InstanciaVC {
    <<pendiente>>
  }

  class Reductor3SATaVC {
    <<pendiente>>
    +Reducir(Formula3SAT formula)$ InstanciaVC
  }

  class EscritorInstancia {
    <<pendiente>>
    +Escribir(InstanciaVC instancia, Formula3SAT formula, string ruta)$ void
  }

  Formula3SAT "1" *-- "m" Clausula
  Clausula "1" *-- "3" Literal
  LectorFormula ..> Formula3SAT : crea
  Uso ..> Argumentos : crea
  Reductor3SATaVC ..> Formula3SAT : usa
  Reductor3SATaVC ..> InstanciaVC : crea
  EscritorInstancia ..> InstanciaVC : usa
```

### Decisiones de diseño

| Decisión | Motivo |
|---|---|
| `Literal` es un `struct` con campos públicos | Es un dato pasivo sin invariantes propias; una clase con getters no aporta nada |
| `Clausula` es un alias de `std::array<Literal, 3>` | El tamaño fijo garantiza en el propio tipo que toda cláusula tiene exactamente 3 literales, sin necesidad de una clase |
| `Literal` guarda un índice, no el nombre | La reducción trabaja con índices (vértices `2i` y `2i + 1`); los nombres solo hacen falta al leer y al escribir |
| Índices internos desde 0, como `std::size_t` | Coinciden con los índices de `std::vector` y con la numeración de vértices de `formato.md` |
| `Formula3SAT` comprueba en su constructor que todo literal apunta a una variable existente | La clase garantiza su invariante aunque se construya sin pasar por `LectorFormula` |
| `LectorFormula::LeerCadena` además de `LeerFichero` | Permite probar la lectura sin crear ficheros |
| nlohmann/json solo se incluye en `lector_formula.cc` | Quien usa `LectorFormula` no depende de la librería |
| `EscritorInstancia` recibe también la `Formula3SAT` | La necesita para traducir los índices de los literales a nombres (`"x1"`, `"-x1"`) |
| Lector, reductor y escritor con métodos estáticos | No guardan estado entre llamadas |
| Argumentos, uso y ayuda en un módulo propio (`uso`) | `main` queda limitado a coordinar las fases y gestionar los errores |

## Jerarquía de errores

Todas las excepciones propias derivan de `Error`. `main` captura `ErrorArgumentos`,
`ErrorFichero` y `ErrorFormato` por separado para dar un mensaje adecuado; las
subclases de `ErrorFormato` permiten que las pruebas comprueben el tipo exacto
de fallo.

```mermaid
classDiagram
  direction TB
  class exception {
    <<std>>
  }
  class Error {
    -string mensaje_
    +Error(string mensaje)
    +what() const char*
  }
  exception <|-- Error
  Error <|-- ErrorArgumentos
  Error <|-- ErrorFichero
  Error <|-- ErrorFormato
  ErrorFormato <|-- ErrorJsonMalFormado
  ErrorFormato <|-- ErrorCampo
  ErrorFormato <|-- ErrorVariable
  ErrorFormato <|-- ErrorClausula
```

| Excepción | Se lanza cuando |
|---|---|
| `ErrorArgumentos` | El número de argumentos no es 2 (y no se ha pedido ayuda) |
| `ErrorFichero` | El fichero de entrada no se puede abrir |
| `ErrorJsonMalFormado` | El texto no es un JSON bien formado o su raíz no es un objeto |
| `ErrorCampo` | Falta un campo obligatorio, tiene un tipo incorrecto o `problema` no es `"3SAT"` |
| `ErrorVariable` | Un nombre de variable está vacío, empieza por `-` o está repetido |
| `ErrorClausula` | No hay cláusulas, alguna no tiene 3 literales, o un literal está vacío o usa una variable no declarada |

## Diagrama de flujo

```mermaid
flowchart TD
  inicio([Inicio]) --> ayuda{"¿Algún argumento<br/>es -h o --help?"}
  ayuda -- Sí --> mostrar_ayuda[Mostrar ayuda]
  mostrar_ayuda --> fin_ok([Fin: código 0])
  ayuda -- No --> argumentos{"¿2 argumentos?"}
  argumentos -- No --> error_argumentos["ErrorArgumentos:<br/>mostrar error y uso"]
  argumentos -- Sí --> abrir{"¿Se puede abrir<br/>el fichero de entrada?"}
  abrir -- No --> error_fichero["ErrorFichero"]
  abrir -- Sí --> json_valido{"¿JSON bien formado<br/>y raíz objeto?"}
  json_valido -- No --> error_formato["ErrorFormato<br/>(subclase concreta)"]
  json_valido -- Sí --> validar{"¿Cumple las reglas<br/>de docs/formato.md?"}
  validar -- No --> error_formato
  validar -- Sí --> formula[Construir Formula3SAT]
  formula --> reducir["Reducir a InstanciaVC<br/>(pendiente, rol E)"]
  reducir --> escribir["Escribir la salida en JSON<br/>(pendiente, rol D)"]
  escribir --> fin_ok
  error_argumentos --> fin_error([Fin: código 1])
  error_fichero --> fin_error
  error_formato --> fin_error
```

## Organización de ficheros

| Fichero | Contenido | Rol | Estado |
|---|---|---|---|
| `include/errores.h` | Jerarquía de excepciones | D | Hecho |
| `include/formula_3sat.h`, `src/formula_3sat.cc` | `Literal`, `Clausula`, `Formula3SAT` | D | Hecho |
| `include/lector_formula.h`, `src/lector_formula.cc` | `LectorFormula` | D | Hecho |
| `include/uso.h`, `src/uso.cc` | `Argumentos`, procesamiento de argumentos, uso y ayuda | D | Hecho |
| `src/main.cc` | Coordinación de las fases y gestión de errores | D | Hecho (falta integrar E y escritura) |
| `include/instancia_vc.h`, `src/instancia_vc.cc` | `InstanciaVC` y sus vértices y aristas | D + E | Pendiente de acordar |
| `include/reductor_3sat_a_vc.h`, `src/reductor_3sat_a_vc.cc` | `Reductor3SATaVC` | E | Pendiente |
| `include/escritor_instancia.h`, `src/escritor_instancia.cc` | `EscritorInstancia` | D | Pendiente |

## Pendiente de acordar entre D y E

La interfaz pública de `InstanciaVC`: cómo se representan los vértices (con su
tipo, literal y cláusula de origen, según `formato.md`), las aristas y la cota B,
y qué métodos de consulta necesita el escritor. Debe cerrarse antes de que E
empiece el reductor y D el escritor.