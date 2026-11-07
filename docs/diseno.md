# Diseño del programa

> Propuesta del rol D. Cualquier cambio en las clases se refleja aquí mediante PR.

## Visión general

El programa sigue tres fases independientes, cada una a cargo de una clase:

1. **Lectura** (`LectorFormula`): lee el JSON de entrada, lo valida según
   [`formato.md`](formato.md) y construye una `Formula3SAT`.
2. **Reducción** (`Reductor3SATaVC`): transforma la `Formula3SAT` en una
   `InstanciaVC` aplicando la construcción de Garey y Johnson.
3. **Escritura** (`EscritorInstancia`): convierte la `InstanciaVC` en el JSON de salida.

Separar las fases permite que D (lectura y escritura) y E (reducción) trabajen en
paralelo: lo único que comparten son las clases del modelo de datos.

## Diagrama de clases

```mermaid
classDiagram
  direction LR

  class Literal {
    -size_t indice_variable_
    -bool negado_
    +Literal(size_t indice_variable, bool negado)
    +IndiceVariable() size_t
    +EsNegado() bool
  }

  class Clausula {
    -array~Literal~ literales_
    +Clausula(array~Literal~ literales)
    +Literales() array~Literal~
  }

  class Formula3SAT {
    -vector~string~ nombres_variables_
    -vector~Clausula~ clausulas_
    +NumVariables() size_t
    +NumClausulas() size_t
    +NombreVariable(size_t indice) string
    +Clausulas() vector~Clausula~
  }

  class TipoVertice {
    <<enumeration>>
    kVariable
    kClausula
  }

  class Vertice {
    -size_t id_
    -TipoVertice tipo_
    -Literal literal_
    -optional~size_t~ indice_clausula_
  }

  class InstanciaVC {
    -vector~Vertice~ vertices_
    -vector~Arista~ aristas_
    -size_t cota_
    +NumVertices() size_t
    +NumAristas() size_t
    +Cota() size_t
  }

  class LectorFormula {
    +Leer(string ruta)$ Formula3SAT
  }

  class Reductor3SATaVC {
    +Reducir(Formula3SAT formula)$ InstanciaVC
  }

  class EscritorInstancia {
    +Escribir(InstanciaVC instancia, Formula3SAT formula, string ruta)$ void
  }

  Formula3SAT "1" *-- "m" Clausula
  Clausula "1" *-- "3" Literal
  InstanciaVC "1" *-- "2n + 3m" Vertice
  Vertice --> TipoVertice
  Vertice --> Literal
  LectorFormula ..> Formula3SAT : crea
  Reductor3SATaVC ..> Formula3SAT : usa
  Reductor3SATaVC ..> InstanciaVC : crea
  EscritorInstancia ..> InstanciaVC : usa
```

### Decisiones de diseño

| Decisión | Motivo |
|---|---|
| `Literal` guarda un índice, no el nombre | La reducción trabaja con índices (vértices `2i` y `2i + 1`); los nombres solo hacen falta al leer y al escribir |
| Índices internos desde 0 | Coinciden con los índices de `std::vector` y con la numeración de vértices de `formato.md` |
| `Clausula` usa `std::array` de 3 literales | El tamaño fijo garantiza en el propio tipo que toda cláusula tiene exactamente 3 literales |
| `Arista` es `std::pair<size_t, size_t>` | Un alias (`using Arista = ...`) basta; no necesita clase propia |
| `indice_clausula_` es `std::optional` | Solo existe en los vértices de cláusula |
| `EscritorInstancia` recibe también la `Formula3SAT` | La necesita para traducir los índices de los literales a nombres (`"x1"`, `"-x1"`) |
| Lector, reductor y escritor con métodos estáticos | No guardan estado entre llamadas |
| Errores de entrada mediante excepción | `LectorFormula` lanza una excepción con el motivo; `main` la captura, muestra el error y termina con código 1 |

## Diagrama de flujo

```mermaid
flowchart TD
  inicio([Inicio]) --> argumentos{"¿2 argumentos?<br/>entrada y salida"}
  argumentos -- No --> error_uso[Mostrar uso correcto]
  argumentos -- Sí --> leer[Leer fichero de entrada]
  leer --> json_valido{"¿JSON bien formado?"}
  json_valido -- No --> error_entrada[Mostrar error]
  json_valido -- Sí --> validar{"¿Cumple las reglas<br/>de docs/formato.md?"}
  validar -- No --> error_entrada
  validar -- Sí --> formula[Construir Formula3SAT]
  formula --> vert_var["Crear 2n vértices de variable<br/>y n aristas de variable"]
  vert_var --> vert_cla["Crear 3m vértices de cláusula<br/>y 3m aristas de triángulo"]
  vert_cla --> comunicacion["Crear 3m aristas de comunicación"]
  comunicacion --> cota["B = n + 2m"]
  cota --> escribir[Escribir InstanciaVC en JSON]
  escribir --> fin_ok([Fin: código 0])
  error_uso --> fin_error([Fin: código 1])
  error_entrada --> fin_error
```

## Organización de ficheros

| Fichero | Contenido | Rol |
|---|---|---|
| `include/literal.h`, `src/literal.cc` | `Literal` | D |
| `include/clausula.h`, `src/clausula.cc` | `Clausula` | D |
| `include/formula_3sat.h`, `src/formula_3sat.cc` | `Formula3SAT` | D |
| `include/instancia_vc.h`, `src/instancia_vc.cc` | `TipoVertice`, `Vertice`, `Arista`, `InstanciaVC` | D |
| `include/lector_formula.h`, `src/lector_formula.cc` | `LectorFormula` | D |
| `include/escritor_instancia.h`, `src/escritor_instancia.cc` | `EscritorInstancia` | D |
| `include/reductor_3sat_a_vc.h`, `src/reductor_3sat_a_vc.cc` | `Reductor3SATaVC` | E |
| `src/main.cc` | Argumentos, llamada a las tres fases y gestión de errores | D |