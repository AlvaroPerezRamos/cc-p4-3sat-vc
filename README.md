# Práctica 4 – Complejidad Computacional
## Reducción polinomial: 3SAT → Vertex Cover (Grupo 3)

Universidad de La Laguna · Grado en Ingeniería Informática · Curso 2026/27

### Entregables
- **Memoria**: problemas involucrados, algoritmo de reducción, demostración de la
  equivalencia y justificación del coste polinomial (`memoria/`).
- **Código**: lee una instancia de 3SAT y genera la instancia equivalente de
  Vertex Cover, ambas en JSON (`src/`).
- **Presentación**: 15 min de exposición + 10 min de preguntas (`presentacion/`).

### Roles
| Rol | Responsabilidad | Integrantes |
|---|---|---|
| A – Problemas | Definición formal de 3SAT y VC, VC ∈ NP | |
| B – Construcción | Gadgets de variable y cláusula, valor de K | |
| C – Corrección y complejidad | Equivalencia (⇒ y ⇐), coste polinomial | |
| D – Datos y E/S | Formato JSON, lectura/validación, salida | |
| E – Algoritmo | Implementación de la transformación | |
| F – Pruebas e integración | Tests, verificador, presentación, demo | |

### Flujo de trabajo
1. Nadie sube directamente a `main`: cada tarea va en su propia rama.
2. Nombre de ramas: `rol/descripcion` (ej. `b/gadgets-clausula`, `e/transformacion`).
3. Toda PR necesita la aprobación de la pareja de revisión cruzada:
   A ↔ D, B ↔ E, C ↔ F.
4. Cualquier cambio en el formato JSON se actualiza primero en `docs/formato.md`.

### Uso
_Pendiente de elegir lenguaje._

### Referencias
- Garey, M. R., y Johnson, D. S. (1979). *Computers and Intractability: A Guide
  to the Theory of NP-Completeness*. W. H. Freeman.
- Sipser, M. (2013). *Introduction to the Theory of Computation* (3.ª ed.).
  Cengage Learning.