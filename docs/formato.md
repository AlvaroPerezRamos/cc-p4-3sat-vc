# Formato de las instancias

> Formato acordado por el grupo mediante votación (cierres: 7, 10 y 11 de
> noviembre de 2026). Cualquier cambio se refleja primero en este documento,
> mediante PR, y se avisa al grupo antes de modificar el código.

## 1. Entrada: instancia de 3SAT

### Estructura

```json
{
  "problema": "3SAT",
  "variables": ["x1", "x2", "x3"],
  "clausulas": [["x1", "-x2", "x3"], ["-x1", "x2", "x3"]]
}
```

| Campo | Tipo | Descripción |
|---|---|---|
| `problema` | cadena | Siempre `"3SAT"` |
| `variables` | lista de cadenas | Nombres de las variables. Determina n = número de variables |
| `clausulas` | lista de listas de cadenas | Cada cláusula es una lista de literales. Determina m = número de cláusulas |

Los tres campos son obligatorios. Cualquier otro campo (por ejemplo, `"descripcion"`)
se **ignora**.

### Literales

- Un literal positivo es el nombre de la variable: `"x2"`.
- Un literal negado es el nombre precedido de `-`: `"-x2"` representa ¬x2.
- Se usa `-` y no `¬` para evitar problemas de codificación Unicode en C++.

### Reglas de validación

La entrada se **rechaza** si:

1. El fichero no es un JSON bien formado.
2. Algún objeto del JSON contiene una **clave repetida**.
3. Falta alguno de los campos obligatorios o tiene un tipo distinto al indicado.
4. `problema` no es `"3SAT"`.
5. Algún nombre de `variables` está vacío, está repetido, empieza por `-` o
   contiene algún **carácter de espacio en blanco** (espacio, tabulador, salto
   de línea, etc.).
6. `clausulas` está vacía: debe haber **al menos una cláusula**.
7. Alguna cláusula no tiene **exactamente 3 literales**.
8. Algún literal hace referencia a una variable que no aparece en `variables`.

Se **aceptan**:

- Literales repetidos en una misma cláusula: `["x1", "x1", "x2"]`.
- Literales complementarios en una misma cláusula: `["x1", "-x1", "x2"]`.
- Variables declaradas que no aparecen en ninguna cláusula. Su componente de
  variable se genera igualmente.

Como toda cláusula tiene literales y todo literal debe hacer referencia a una
variable declarada, una entrada válida tiene siempre n ≥ 1 y m ≥ 1, y por tanto B ≥ 3.

## 2. Ficheros y ejecución

### Errores

El programa termina con un error si:

1. La ruta de entrada no existe, no se puede leer o **no es un fichero regular**
   (por ejemplo, es una carpeta).
2. La ruta de entrada y la de salida corresponden al **mismo fichero**, aunque
   estén escritas de forma distinta (por ejemplo, `datos.json` y `./datos.json`).
3. La entrada no cumple las reglas de validación del apartado 1.
4. No se puede escribir el fichero de salida.

Ante cualquier error:

- Se muestra un mensaje por la salida de error (`stderr`) indicando el motivo.
- El programa termina con **código de salida 1**.
- **No se crea** el fichero de salida.

### Avisos

Un aviso informa de una situación que no impide la ejecución:

- Se muestra por la salida de error (`stderr`) con el prefijo `Aviso: `.
- **No cambia el código de salida**: si no hay errores, el programa termina con 0.

Casos que producen aviso:

| Caso | Comportamiento |
|---|---|
| El fichero de salida ya existe | Se sobrescribe y se muestra un aviso |

## 3. Salida: instancia de Vertex Cover

### Estructura

```json
{
  "problema": "VERTEX_COVER",
  "B": 7,
  "vertices": [
    { "id": 0, "tipo": "variable", "literal": "x1" },
    { "id": 6, "tipo": "clausula", "clausula": 0, "literal": "x1" }
  ],
  "aristas": [[0, 1], [6, 0]]
}
```

| Campo | Tipo | Descripción |
|---|---|---|
| `problema` | cadena | Siempre `"VERTEX_COVER"` |
| `B` | entero | Cota de la cobertura: B = n + 2m |
| `vertices` | lista de objetos | Todos los vértices del grafo, ordenados por `id` |
| `aristas` | lista de pares de enteros | Cada arista `[u, v]` une los vértices con ids `u` y `v` |

Campos de cada vértice:

| Campo | Presente en | Descripción |
|---|---|---|
| `id` | todos | Identificador entero, consecutivo desde 0 |
| `tipo` | todos | `"variable"` o `"clausula"` |
| `literal` | todos | Literal que representa el vértice, con el mismo formato que la entrada |
| `clausula` | solo `tipo = "clausula"` | Índice de la cláusula de origen, desde 0 |

### Orden de los vértices

Con n variables y m cláusulas hay **2n + 3m vértices**:

1. **Vértices de variable**: para la variable i-ésima (i desde 0), el vértice
   `2i` representa el literal positivo y el `2i + 1` el negado.
2. **Vértices de cláusula**: para la cláusula j (desde 0) y la posición k ∈ {0, 1, 2}
   del literal dentro de ella, el vértice es `2n + 3j + k`.

### Orden de las aristas

Hay **n + 6m aristas**, en este orden:

1. **Aristas de variable** (n): `[2i, 2i + 1]` para cada variable i.
2. **Aristas de triángulo** (3m): para cada cláusula j, con a = 2n + 3j:
   `[a, a + 1]`, `[a, a + 2]`, `[a + 1, a + 2]`.
3. **Aristas de comunicación** (3m): para cada cláusula j y posición k,
   `[vértice de cláusula, vértice de variable de su mismo literal]`.

## 4. Ejemplo completo

Fórmula: (x1 ∨ ¬x2 ∨ x3) ∧ (¬x1 ∨ x2 ∨ x3). n = 3, m = 2.

### Entrada

```json
{
  "problema": "3SAT",
  "variables": ["x1", "x2", "x3"],
  "clausulas": [["x1", "-x2", "x3"], ["-x1", "x2", "x3"]]
}
```

### Salida

12 vértices (2n + 3m), 15 aristas (n + 6m) y B = 7 (n + 2m).

```json
{
  "problema": "VERTEX_COVER",
  "B": 7,
  "vertices": [
    { "id": 0,  "tipo": "variable", "literal": "x1" },
    { "id": 1,  "tipo": "variable", "literal": "-x1" },
    { "id": 2,  "tipo": "variable", "literal": "x2" },
    { "id": 3,  "tipo": "variable", "literal": "-x2" },
    { "id": 4,  "tipo": "variable", "literal": "x3" },
    { "id": 5,  "tipo": "variable", "literal": "-x3" },
    { "id": 6,  "tipo": "clausula", "clausula": 0, "literal": "x1" },
    { "id": 7,  "tipo": "clausula", "clausula": 0, "literal": "-x2" },
    { "id": 8,  "tipo": "clausula", "clausula": 0, "literal": "x3" },
    { "id": 9,  "tipo": "clausula", "clausula": 1, "literal": "-x1" },
    { "id": 10, "tipo": "clausula", "clausula": 1, "literal": "x2" },
    { "id": 11, "tipo": "clausula", "clausula": 1, "literal": "x3" }
  ],
  "aristas": [
    [0, 1], [2, 3], [4, 5],
    [6, 7], [6, 8], [7, 8],
    [9, 10], [9, 11], [10, 11],
    [6, 0], [7, 3], [8, 4],
    [9, 1], [10, 2], [11, 4]
  ]
}
```

### Comprobación

La asignación x1 = x2 = x3 = verdadero satisface la fórmula. La cobertura
correspondiente es **{0, 2, 4, 7, 8, 9, 11}**, de tamaño 7 = B, y cubre las 15 aristas.