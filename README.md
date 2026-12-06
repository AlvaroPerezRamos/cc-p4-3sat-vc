# Práctica 4 – Complejidad Computacional
## Reducción polinomial: 3SAT → Vertex Cover (Grupo 3)

Universidad de La Laguna · Grado en Ingeniería Informática · Curso 2026/27

### Entregables
- **Memoria**: problemas involucrados, algoritmo de reducción, demostración de la
  equivalencia y justificación del coste polinomial (`memoria/`).
- **Código**: lee una instancia de 3SAT y genera la instancia equivalente de
  Vertex Cover, ambas en JSON (`src/`, `include/`).
- **Presentación**: 15 min de exposición + 10 min de preguntas (`presentacion/`).

### Organización
- **Coordinación**: Álvaro Pérez Ramos. Supervisa el avance de todas las partes,
  integra el trabajo y realiza los merges a `main`.
- Cada rol tiene uno o dos responsables, pero **todos los integrantes deben poder
  explicar la reducción completa** en el turno de preguntas.
- El código se desarrolla en parejas: cada miembro implementa una parte y la
  pareja revisa y corrige el trabajo del otro.

### Roles
| Rol | Responsabilidad | Integrantes |
|---|---|---|
| A – Problemas | Definición formal de 3SAT y VC, VC ∈ NP | Álvaro Pérez, Daniel Palenzuela |
| B – Construcción | Gadgets de variable y cláusula, valor de B | Andrés Riera, Lucas de Vera |
| C – Corrección y complejidad | Equivalencia (⇒ y ⇐), coste polinomial | Alejandro Feo, Celia Pérez |
| D – Datos y E/S | Formato JSON, lectura/validación, salida | Álvaro Pérez, Lucas de Vera |
| E – Algoritmo | Implementación de la transformación | Andrés Riera, Celia Pérez |
| F – Pruebas e integración | Tests, verificador, presentación, demo | Daniel Palenzuela, Alejandro Feo |

Revisión cruzada de la teoría (cada uno debe entender la parte de su pareja):
A ↔ E, B ↔ F, C ↔ D.

### Flujo de trabajo
1. Nadie sube directamente a `main`: cada tarea va en su propia rama.
2. Nombre de ramas: `rol/descripcion` (ej. `d/lectura-json`, `e/transformacion`).
3. Toda PR debe estar revisada por al menos un integrante que **no** haya
   participado en ese código. El merge a `main` lo hace la coordinación.
4. Cualquier cambio en el formato JSON se actualiza primero en `docs/formato.md`
   y se avisa al grupo antes de tocar el código.
5. Antes de abrir una PR, las pruebas tienen que pasar en local
   (`ctest --test-dir build`): el CI las vuelve a lanzar y no deja fusionar si alguna falla.

### Tecnologías
- **Lenguaje**: C++17.
- **Compilación**: CMake (≥ 3.16).
- **JSON**: [nlohmann/json](https://github.com/nlohmann/json), descargada
  automáticamente por CMake (`FetchContent`) al configurar el proyecto.
- **Pruebas**: CTest y [GoogleTest](https://github.com/google/googletest), también
  descargada automáticamente por CMake.
- **Estilo**: Google C++ Style Guide.
- **Herramientas** (opcional): Python 3 y [Graphviz](https://graphviz.org/).
  Las usan los scripts de `herramientas/` (visualización y verificador); no son
  necesarios para compilar ni ejecutar el programa.
- **Memoria** (opcional): LaTeX (pdfLaTeX + Biber). Ver [`memoria/README.md`](memoria/README.md).

### Estructura del repositorio
```
include/               Cabeceras (.h)
src/                   Implementación (.cc) y programa principal
instancias/entradas/   Instancias 3SAT: ejemplo-*, limite-* (válidas) y error-* (inválidas)
instancias/salidas/    Instancias VC esperadas (JSON), con el mismo nombre que su entrada
herramientas/          Visualización del grafo y verificador de la equivalencia
tests/                 Pruebas: programa/ (programa completo) y unitarias/ (GoogleTest)
docs/                  Formato de las instancias y decisiones de diseño
memoria/               Memoria en LaTeX y sus figuras
presentacion/          Diapositivas de la exposición
CMakeLists.txt         Configuración de compilación
```

El diseño del programa (diagrama de clases, jerarquía de errores y diagrama de
flujo) está en [`docs/diseno.md`](docs/diseno.md).

### Uso
**Requisitos**:
- Compilador con soporte de C++17 (g++ ≥ 9 o clang ≥ 10).
- CMake ≥ 3.16.
- Conexión a internet en la primera configuración (descarga de nlohmann/json y GoogleTest).

**Compilación** (desde la raíz del repositorio):
```bash
cmake -S . -B build
cmake --build build
```

**Ejecución**:
```bash
./build/reduccion <entrada_3sat.json> <salida_vc.json>
./build/reduccion --help
```

Ejemplo:
```bash
./build/reduccion instancias/entradas/ejemplo-correcto.json salida.json
```

El programa termina con código 0 si la reducción se completa y con código 1
ante cualquier error; en ese caso muestra el motivo por la salida de error y no
crea el fichero de salida. Si el fichero de salida ya existe, se sobrescribe y
se muestra un aviso.

El formato de los ficheros de entrada y salida está descrito en
[`docs/formato.md`](docs/formato.md).

### Pruebas
```bash
ctest --test-dir build --output-on-failure    # todas
ctest --test-dir build -L errores             # solo un grupo
```

Grupos (etiquetas): `humo`, `ficheros`, `validas`, `errores`, `equivalencia` y `unitarias`.
Las de `equivalencia` comprueban por fuerza bruta que la fórmula es satisfacible si y solo
si el grafo tiene una cobertura de tamaño ≤ B (`herramientas/comprobar_equivalencia.py`).

**Cómo añadir pruebas**: ver [`tests/README.md`](tests/README.md). Las entradas válidas
y las pruebas unitarias se registran solas; las de error necesitan una línea en
`tests/programa/errores.cmake`.

**Cobertura** (requiere `gcovr`):
```bash
cmake -S . -B build -DCOBERTURA=ON
cmake --build build && ctest --test-dir build
cmake --build build --target cobertura        # informe en build/cobertura/index.html
```

### Visualización
`herramientas/visualizar_grafo.py` dibuja el grafo de una salida del programa
con la disposición de Garey y Johnson: vértices de variable arriba, triángulos
de cláusula debajo y un estilo distinto para cada tipo de arista.

```bash
sudo apt install graphviz     # solo la primera vez
python3 herramientas/visualizar_grafo.py salida.json grafo.png
```

- El formato de la imagen depende de la extensión: `.png`, `.svg`, `.pdf` o
  `.dot` (este último no necesita Graphviz).
- Con `--cobertura` se resaltan unos vértices y se comprueba si forman una
  cobertura de tamaño ≤ B:
  ```bash
  python3 herramientas/visualizar_grafo.py instancias/salidas/ejemplo-correcto.json grafo.png \
      --cobertura 0,2,4,7,8,9,11
  ```

Las imágenes generadas no se versionan (ver `.gitignore`), salvo las que usa la
memoria (`memoria/figuras/` y `memoria/imagenes/`).

### Memoria
La memoria está en [`memoria/`](memoria/). Para compilarla (con LaTeX instalado):
```bash
cd memoria
latexmk -pdf main
```
Cómo instalar LaTeX, compilar sin instalar nada y las normas de redacción, en
[`memoria/README.md`](memoria/README.md).

### Integrantes
- Álvaro Pérez Ramos (coordinación)
- Andrés David Riera Rivera
- Daniel Palenzuela Álvarez
- Lucas de Vera Gil
- Alejandro Feo Martín
- Celia Pérez Martín

### Licencia
Distribuido bajo licencia MIT. Ver [`LICENSE`](LICENSE).

### Referencias
- Garey, M. R., y Johnson, D. S. (1979). *Computers and Intractability: A Guide
  to the Theory of NP-Completeness*. W. H. Freeman.
- Sipser, M. (2013). *Introduction to the Theory of Computation* (3.ª ed.).
  Cengage Learning.