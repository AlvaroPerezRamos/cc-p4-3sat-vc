# Práctica 4 – Complejidad Computacional
## Reducción polinomial: 3SAT → Vertex Cover (Grupo 3)

Universidad de La Laguna · Grado en Ingeniería Informática · Curso 2026/27

### Entregables
- **Memoria**: problemas involucrados, algoritmo de reducción, demostración de la
  equivalencia y justificación del coste polinomial. Se redacta en LaTeX fuera de
  este repositorio.
- **Código**: lee una instancia de 3SAT y genera la instancia equivalente de
  Vertex Cover, ambas en JSON (`src/`, `include/`).
- **Presentación**: 15 min de exposición + 10 min de preguntas.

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
| A – Problemas | Definición formal de 3SAT y VC, VC ∈ NP | |
| B – Construcción | Gadgets de variable y cláusula, valor de K | |
| C – Corrección y complejidad | Equivalencia (⇒ y ⇐), coste polinomial | |
| D – Datos y E/S | Formato JSON, lectura/validación, salida | |
| E – Algoritmo | Implementación de la transformación | |
| F – Pruebas e integración | Tests, verificador, presentación, demo | |

Revisión cruzada de la teoría (cada uno debe entender la parte de su pareja):
A ↔ D, B ↔ E, C ↔ F.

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
include/        Cabeceras (.h)
src/            Implementación (.cc) y programa principal
data/           Instancias 3SAT de ejemplo y salidas VC esperadas
tests/          Pruebas y verificador
docs/           Documentación del formato y decisiones de diseño
CMakeLists.txt  Configuración de compilación
```

### Uso
**Requisitos**: compilador con soporte de C++17 (g++ ≥ 9 o clang ≥ 10) y CMake ≥ 3.16.
conexión a internet en la primera compilación.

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
./build/reduccion data/ejemplo.json salida.json
```

El formato de los ficheros de entrada y salida está descrito en
[`docs/formato.md`](docs/formato.md).

### Integrantes
- Álvaro Pérez Ramos (coordinación)
- _Pendiente_

### Licencia
Distribuido bajo licencia MIT. Ver [`LICENSE`](LICENSE).

### Referencias
- Garey, M. R., y Johnson, D. S. (1979). *Computers and Intractability: A Guide
  to the Theory of NP-Completeness*. W. H. Freeman.
- Sipser, M. (2013). *Introduction to the Theory of Computation* (3.ª ed.).
  Cengage Learning.
