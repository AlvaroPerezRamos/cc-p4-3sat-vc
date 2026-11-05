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

### Tecnologías
- **Lenguaje**: C++17.
- **Compilación**: CMake (≥ 3.16).
- **JSON**: [nlohmann/json](https://github.com/nlohmann/json), descargada
  automáticamente por CMake (`FetchContent`) al configurar el proyecto.
- **Estilo**: Google C++ Style Guide.

### Estructura del repositorio
```
include/               Cabeceras (.h)
src/                   Implementación (.cc) y programa principal
instancias/entradas/   Instancias 3SAT de ejemplo (JSON)
instancias/salidas/    Instancias VC generadas o esperadas (JSON)
tests/                 Pruebas y verificador
docs/                  Formato de las instancias y decisiones de diseño
memoria/               Memoria en LaTeX y sus figuras
presentacion/          Diapositivas de la exposición
CMakeLists.txt         Configuración de compilación
```

### Uso
**Requisitos**:
- Compilador con soporte de C++17 (g++ ≥ 9 o clang ≥ 10).
- CMake ≥ 3.16.
- Conexión a internet en la primera configuración (descarga de nlohmann/json).

**Compilación** (desde la raíz del repositorio):
```bash
cmake -S . -B build
cmake --build build
```

**Ejecución** _(interfaz provisional)_:
```bash
./build/reduccion <entrada_3sat.json> <salida_vc.json>
```

Ejemplo:
```bash
./build/reduccion instancias/entradas/ejemplo.json instancias/salidas/ejemplo.json
```

El formato de los ficheros de entrada y salida está descrito en
[`docs/formato.md`](docs/formato.md).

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
