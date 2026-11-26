# Diseño del programa

> Documento del rol D. Refleja el código de `main`; cualquier cambio en las
> clases se actualiza aquí mediante PR.

## Visión general

El programa sigue tres fases independientes, cada una a cargo de un módulo:

1. **Lectura** (`LectorFormula`): lee el JSON de entrada, lo valida según
   [`formato.md`](formato.md) y construye una `Formula3SAT`.
2. **Reducción** (`Reductor3SATaVC`): transforma la `Formula3SAT` en una
   `InstanciaVC` aplicando la construcción de Garey y Johnson.
3. **Escritura** (`EscritorInstancia`): convierte la `InstanciaVC` en el JSON
   de salida.

`main` solo coordina las fases: procesa los argumentos (módulo `uso`), llama
a cada fase, muestra los avisos y captura todas las excepciones en un único punto.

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

  class Vertice {
    <<struct>>
    +size_t indice_vertice
    +string nombre
    +bool es_variable
    +optional~size_t~ indice_clausula
  }

  class Arista {
    <<alias>>
    pair~size_t, size_t~
  }

  class InstanciaVC {
    -vector~Vertice~ vertices_
    -vector~Arista~ aristas_
    -size_t cota_
    +InstanciaVC(vector~Vertice~ vertices, vector~Arista~ aristas, size_t cota)
    +NumVertices() size_t
    +NumAristas() size_t
    +Vertices() vector~Vertice~
    +Aristas() vector~Arista~
    +Cota() size_t
  }

  class LectorFormula {
    +LeerFichero(string ruta_fichero)$ Formula3SAT
    +LeerCadena(string texto_json)$ Formula3SAT
  }

  class Reductor3SATaVC {
    +Reducir(Formula3SAT formula)$ InstanciaVC
  }

  class EscritorInstancia {
    +ATexto(InstanciaVC instancia)$ string
    +Escribir(InstanciaVC instancia, string ruta_salida)$ bool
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

  Formula3SAT "1" *-- "m" Clausula
  Clausula "1" *-- "3" Literal
  InstanciaVC "1" *-- "2n + 3m" Vertice
  InstanciaVC "1" *-- "n + 6m" Arista
  LectorFormula ..> Formula3SAT : crea
  Reductor3SATaVC ..> Formula3SAT : usa
  Reductor3SATaVC ..> InstanciaVC : crea
  EscritorInstancia ..> InstanciaVC : usa
  Uso ..> Argumentos : crea
```

### Decisiones de diseño

| Decisión | Motivo |
|---|---|
| `Literal` es un `struct` con campos públicos | Es un dato pasivo sin invariantes propias; una clase con getters no aporta nada |
| `Clausula` es un alias de `std::array<Literal, 3>` | El tamaño fijo garantiza en el propio tipo que toda cláusula tiene exactamente 3 literales |
| `Literal` guarda un índice, no el nombre | La reducción trabaja con índices (vértices `2i` y `2i + 1`); los nombres solo hacen falta al leer y al escribir |
| Índices internos desde 0, como `std::size_t` | Coinciden con los índices de `std::vector` y con la numeración de vértices de `formato.md` |
| Cada `Vertice` guarda su literal como texto (`nombre`) | El escritor no necesita la `Formula3SAT` para traducir índices a nombres |
| `indice_clausula` es `std::optional` | Solo existe en los vértices de cláusula |
| `Arista` es un par de índices | Coincide con el formato de salida y no duplica los datos de los vértices |
| `Formula3SAT` e `InstanciaVC` comprueban sus invariantes en el constructor | Garantizan que son válidas aunque se construyan sin pasar por el lector o el reductor |
| `LeerCadena` y `ATexto` además de las versiones con fichero | Permiten probar la lectura y la escritura sin crear ficheros |
| nlohmann/json solo se incluye en los `.cc` del lector y el escritor | Quien usa esas clases no depende de la librería |
| El escritor escribe en un temporal y lo renombra | Si algo falla, no queda un fichero de salida a medias |
| `Escribir` devuelve si sobrescribió, y el aviso lo muestra `main` | Todos los mensajes al usuario salen de un único sitio |
| Lector, reductor y escritor con métodos estáticos | No guardan estado entre llamadas |
| Argumentos, uso y ayuda en un módulo propio (`uso`) | `main` queda limitado a coordinar las fases y gestionar los errores |

## Jerarquía de errores

Todas las excepciones propias derivan de `Error`. `main` captura cada rama por
separado para dar un mensaje adecuado; las subclases de `ErrorFormato` permiten
que las pruebas comprueben el tipo exacto de fallo.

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
  Error <|-- ErrorInstancia
  ErrorFormato <|-- ErrorJsonMalFormado
  ErrorFormato <|-- ErrorCampo
  ErrorFormato <|-- ErrorVariable
  ErrorFormato <|-- ErrorClausula
```

| Excepción | Se lanza cuando |
|---|---|
| `ErrorArgumentos` | El número de argumentos no es 2 (y no se ha pedido ayuda), o la entrada y la salida son el mismo fichero |
| `ErrorFichero` | La entrada no existe, no es un fichero regular (por ejemplo, una carpeta) o no se puede abrir; o la salida no se puede escribir |
| `ErrorJsonMalFormado` | El texto no es un JSON bien formado, su raíz no es un objeto o algún objeto tiene una clave repetida |
| `ErrorCampo` | Falta un campo obligatorio, tiene un tipo incorrecto o `problema` no es `"3SAT"` |
| `ErrorVariable` | Un nombre de variable está vacío, empieza por `-`, contiene espacios o está repetido |
| `ErrorClausula` | No hay cláusulas, alguna no tiene 3 literales, o un literal está vacío o usa una variable no declarada |
| `ErrorInstancia` | La instancia de Vertex Cover construida no es válida. Indica un error de programación en la reducción, no en la entrada |

## Diagrama de flujo

```mermaid
flowchart TD
  inicio([Inicio]) --> ayuda{"¿Algún argumento<br/>es -h o --help?"}
  ayuda -- Sí --> mostrar_ayuda[Mostrar ayuda]
  mostrar_ayuda --> fin_ok([Fin: código 0])
  ayuda -- No --> argumentos{"¿2 argumentos?"}
  argumentos -- No --> error_argumentos["ErrorArgumentos:<br/>mostrar error y uso"]
  argumentos -- Sí --> mismo{"¿Entrada y salida son<br/>el mismo fichero?"}
  mismo -- Sí --> error_argumentos
  mismo -- No --> existe{"¿La entrada existe,<br/>es un fichero regular<br/>y se puede abrir?"}
  existe -- No --> error_fichero["ErrorFichero"]
  existe -- Sí --> json_valido{"¿JSON bien formado,<br/>raíz objeto y sin<br/>claves repetidas?"}
  json_valido -- No --> error_formato["ErrorFormato<br/>(subclase concreta)"]
  json_valido -- Sí --> validar{"¿Cumple las reglas<br/>de docs/formato.md?"}
  validar -- No --> error_formato
  validar -- Sí --> formula[Construir Formula3SAT]
  formula --> reducir["Reducir a InstanciaVC<br/>(Reductor3SATaVC)"]
  reducir --> escribir{"¿Se puede escribir<br/>la salida?"}
  escribir -- No --> error_fichero
  escribir -- Sí --> existia{"¿La salida<br/>ya existía?"}
  existia -- Sí --> aviso["Aviso: se ha sobrescrito"]
  existia -- No --> fin_ok
  aviso --> fin_ok
  error_argumentos --> fin_error([Fin: código 1])
  error_fichero --> fin_error
  error_formato --> fin_error
```

## Organización de ficheros

| Fichero | Contenido | Rol |
|---|---|---|
| `include/errores.h` | Jerarquía de excepciones | D |
| `include/formula_3sat.h`, `src/formula_3sat.cc` | `Literal`, `Clausula`, `Formula3SAT` | D |
| `include/lector_formula.h`, `src/lector_formula.cc` | `LectorFormula` | D |
| `include/instancia_vc.h`, `src/instancia_vc.cc` | `Vertice`, `Arista`, `InstanciaVC` | E |
| `include/reductor_3sat_a_vc.h`, `src/reductor_3sat_a_vc.cc` | `Reductor3SATaVC` | E |
| `include/escritor_instancia.h`, `src/escritor_instancia.cc` | `EscritorInstancia` | D |
| `include/uso.h`, `src/uso.cc` | `Argumentos`, procesamiento de argumentos, uso y ayuda | D |
| `src/main.cc` | Coordinación de las fases, avisos y gestión de errores | D |