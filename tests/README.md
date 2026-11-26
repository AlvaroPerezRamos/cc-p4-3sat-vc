# Pruebas

Las pruebas se ejecutan con CTest y las lanza también GitHub Actions en cada PR.
**Una PR no se puede fusionar si alguna prueba falla.**

```bash
rm -rf build && cmake -S . -B build && cmake --build build
ctest --test-dir build --output-on-failure          # todas
ctest --test-dir build -R humo_                      # solo las que contienen "humo_"
```

## 1. Pruebas del programa completo (ya hay 10)

Están en `tests/CMakeLists.txt`. Ejecutan `reduccion` y comprueban lo que muestra.
Para añadir una:

1. Crear la instancia en `instancias/entradas/`. Nombres:
   - `error-<regla>.json` para entradas que deben rechazarse (ej. `error-clave-repetida.json`).
   - `limite-<caso>.json` para casos válidos pero poco habituales (ej. `limite-literales-repetidos.json`).
   - Se puede añadir un campo `"descripcion"` explicando qué prueba: el programa lo ignora.
2. Registrarla en `tests/CMakeLists.txt`:
   ```cmake
   add_test(NAME error_clave_repetida
            COMMAND reduccion "${DIRECTORIO_ENTRADAS}/error-clave-repetida.json"
                              "${CMAKE_CURRENT_BINARY_DIR}/salida_error_clave_repetida.json")
   set_tests_properties(error_clave_repetida PROPERTIES
                        PASS_REGULAR_EXPRESSION "Clave repetida")
   ```
3. Si es una entrada **válida**, guardar también su salida esperada en `instancias/salidas/` **con el mismo nombre**,
   generada con el programa y **revisada a mano** (no fiarse de la salida sin mirarla), y compararla como hace
   `salida_igual_a_esperada`.

**Reglas:**
- Las pruebas de error comprueban **el mensaje** con `PASS_REGULAR_EXPRESSION`, nunca solo con `WILL_FAIL`:
  una violación de segmento también "falla" y la prueba pasaría sin detectarlo.
- Cada salida se escribe en `${CMAKE_CURRENT_BINARY_DIR}` con un nombre propio, nunca en `instancias/`.
- Si una prueba depende de otra, se encadenan con `FIXTURES_SETUP` / `FIXTURES_REQUIRED`
  (ver `salida_igual_a_esperada`). No se puede suponer un orden de ejecución.

## 2. Pruebas unitarias (pendiente: decidir el framework)

Permiten probar cada clase por separado y llegar a errores que el programa completo no alcanza.
La librería `reduccion_lib` contiene todo el código salvo `main.cc`, así que una prueba solo tiene que enlazar con ella.
Hay dos métodos pensados para esto, que no necesitan ficheros:

- `LectorFormula::LeerCadena(texto_json)`: lee una fórmula desde una cadena.
- `EscritorInstancia::ATexto(instancia)`: devuelve el JSON de salida como cadena.

Recomendación: **GoogleTest** (se descargaría con `FetchContent`, igual que nlohmann/json).
Antes de empezar, decidid el framework y avisad a coordinación para integrarlo en CMake.

## 3. Qué falta por cubrir

Comprobad en cada caso **el tipo de excepción** (en unitarias) o **el mensaje** (en las del programa completo).

**Validación de la entrada** (`docs/formato.md`, apartado 1)
- [ ] JSON mal formado y raíz que no es un objeto → `ErrorJsonMalFormado`
- [ ] Clave repetida → `ErrorJsonMalFormado`
- [ ] Falta cada campo obligatorio / tipo incorrecto / `problema` distinto de `"3SAT"` → `ErrorCampo`
- [ ] Nombre de variable vacío, con `-` inicial, con espacios (también tabulador) o repetido → `ErrorVariable`
- [ ] Sin cláusulas, cláusula con 2 o 4 literales, literal vacío o `"-"`, variable no declarada → `ErrorClausula`

**Casos aceptados** (deben funcionar y dar la salida correcta)
- [ ] Literales repetidos: `["x1", "x1", "x2"]`
- [ ] Literales complementarios: `["x1", "-x1", "x2"]`
- [ ] Variable declarada que no aparece en ninguna cláusula
- [ ] Campos extra en el JSON (se ignoran)

**Ficheros** (`docs/formato.md`, apartado 2)
- [ ] Entrada sin permiso de lectura (`chmod 000`; no funciona ejecutando como root)
- [ ] Salida en una carpeta que no existe → error y **no** se crea ningún fichero

**Reducción**
- [ ] Para varias fórmulas: 2n + 3m vértices, n + 6m aristas y B = n + 2m
- [ ] `InstanciaVC` rechaza aristas fuera de rango, bucles, índices no consecutivos y cota fuera de [1, |V|] → `ErrorInstancia` (solo con unitarias)
- [ ] **Equivalencia**: sobre fórmulas aleatorias pequeñas, la fórmula es satisfacible ⇔ el grafo tiene una cobertura de tamaño ≤ B.
      Coordinación tiene un script de fuerza bruta que lo comprueba y sirve de punto de partida.

## 4. Cobertura

```bash
cmake -S . -B build -DCOBERTURA=ON && cmake --build build
ctest --test-dir build
cmake --build build --target cobertura      # pip install gcovr
```

El informe queda en `build/cobertura/index.html` y marca en rojo las líneas que ninguna prueba ejecuta.
En el CI aparece en el resumen de cada ejecución y se puede descargar desde *Artifacts*.
**Objetivo: que cada línea en rojo esté justificada o tenga su prueba.**