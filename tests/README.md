# Pruebas

Las pruebas se ejecutan con CTest y las lanza también GitHub Actions en cada PR.
**Una PR no se puede fusionar si alguna prueba falla.**

```bash
rm -rf build && cmake -S . -B build && cmake --build build
ctest --test-dir build --output-on-failure      # todas
ctest --test-dir build -L errores               # solo un grupo (ver etiquetas abajo)
ctest --test-dir build -R LectorFormula         # solo las que contienen "LectorFormula"
```

## Organización

`tests/CMakeLists.txt` es el fichero **maestro**: no define pruebas, prepara las rutas comunes e incluye cada grupo
desde su propio fichero. Así cada uno toca solo el fichero de su grupo.

| Fichero | Etiqueta | Qué prueba |
|---|---|---|
| `programa/funciones.cmake` | - | Funciones para registrar pruebas (no define ninguna) |
| `programa/humo.cmake` | `humo` | Argumentos y ayuda |
| `programa/ficheros.cmake` | `ficheros` | Entrada inexistente o carpeta, mismo fichero, salida imposible, aviso de sobrescritura |
| `programa/validas.cmake` | `validas` | Entradas válidas: la salida es igual a la esperada (**automático**) |
| `programa/errores.cmake` | `errores` | Entradas inválidas: el mensaje de error es el esperado |
| `programa/equivalencia.cmake` | `equivalencia` | Satisfacible ⇔ cobertura de tamaño ≤ B, por fuerza bruta |
| `unitarias/test_*.cc` | `unitarias` | Cada clase por separado con GoogleTest (**automático**) |

Las salidas que generan las pruebas van a `build/tests/salidas/`, nunca a `instancias/`.

## 1. Añadir una entrada válida

1. Crear `instancias/entradas/ejemplo-<nombre>.json` o `limite-<nombre>.json`.
   Se puede añadir un campo `"descripcion"` explicando qué prueba: el programa lo ignora.
2. Generar su salida esperada con el **mismo nombre** en `instancias/salidas/` y **revisarla a mano**
   (número de vértices 2n + 3m, aristas n + 6m, B = n + 2m, y que cada arista de comunicación une literales iguales):
   ```bash
   ./build/reduccion instancias/entradas/limite-x.json instancias/salidas/limite-x.json
   ```
3. Volver a configurar (`cmake -S . -B build`). **No hay que tocar ningún `.cmake`**: `validas.cmake` registra una prueba
   por cada fichero de `instancias/salidas/`, y `equivalencia.cmake` la incluye en `equivalencia_instancias`.

Si falta la entrada o la salida esperada, CMake se detiene al configurar y dice cuál falta.

## 2. Añadir una entrada inválida

1. Crear `instancias/entradas/error-<regla>.json`.
2. Registrarla en `programa/errores.cmake`, en el bloque de la regla que incumple, con el mensaje esperado:
   ```cmake
   registrar_test_error(error-clave-repetida "Clave repetida")
   ```
   Si se crea el `.json` y se olvida este paso, CMake se detiene al configurar.

## 3. Añadir una prueba unitaria

Crear `tests/unitarias/test_<clase>.cc` con pruebas `TEST(<Clase>, <QueComprueba>)`. Se compila y registra solo.
Cada `TEST` aparece en CTest por separado como `<Clase>.<QueComprueba>`.
Las rutas `DIRECTORIO_ENTRADAS` y `DIRECTORIO_SALIDAS_PRUEBAS` están definidas para las pruebas que usan ficheros.

## Reglas

- Las pruebas de error comprueban **el mensaje** con `PASS_REGULAR_EXPRESSION`, nunca solo con `WILL_FAIL`:
  una violación de segmento también "falla" y la prueba pasaría sin detectarlo.
- En las unitarias se comprueba **el tipo de excepción** (`EXPECT_THROW(..., ErrorClausula)`), no solo que lance algo.
- Si una prueba depende de otra, se encadenan con `FIXTURES_SETUP` / `FIXTURES_REQUIRED`
  (ver `registrar_test_valida`). No se puede suponer un orden de ejecución.

## Equivalencia y el script de Python

`herramientas/comprobar_equivalencia.py` **no crea ficheros en `instancias/`**. Hace dos cosas:

- Sin opciones: genera fórmulas aleatorias pequeñas (semilla fija) en una carpeta temporal y comprueba la equivalencia.
- Con `--instancias`: comprueba los ficheros que se le pasan y muestra una tabla (n, m, |V|, |E|, B, resultado).
  Es la tabla que usa la memoria en el capítulo de pruebas:
  ```bash
  python3 herramientas/comprobar_equivalencia.py build/reduccion --instancias instancias/entradas/{ejemplo,limite}-*.json
  ```

## Cobertura

```bash
cmake -S . -B build -DCOBERTURA=ON && cmake --build build
ctest --test-dir build
cmake --build build --target cobertura      # pip install gcovr
```

El informe queda en `build/cobertura/index.html` y marca en rojo las líneas que ninguna prueba ejecuta.
En el CI aparece en el resumen de cada ejecución y se puede descargar desde *Artifacts*.

Las líneas que siguen sin cubrir están justificadas: fallos al leer o escribir a mitad de fichero (disco lleno,
permisos) y las ramas de `main.cc` para `ErrorInstancia` y excepciones inesperadas, que solo se alcanzan si hay un
error en el propio programa.
