# Memoria

Memoria de la práctica en LaTeX. Se compila con **pdfLaTeX + Biber**.

## Compilar

Desde esta carpeta (`memoria/`):

```bash
latexmk -pdf main      # compila todo, con las pasadas necesarias
latexmk -c             # borra los ficheros auxiliares (deja el PDF)
```

Sin `latexmk`, a mano y en este orden:

```bash
pdflatex main
biber main
pdflatex main
pdflatex main
```

Si sale `??` en alguna referencia o cita, falta una pasada.
El PDF queda en `memoria/main.pdf` y **no se sube** al repositorio (está en `.gitignore`).

### Instalar LaTeX (Ubuntu / WSL)

```bash
sudo apt update
sudo apt install texlive-latex-base texlive-latex-recommended texlive-latex-extra \
                 texlive-lang-spanish texlive-science texlive-bibtex-extra \
                 texlive-fonts-recommended cm-super biber latexmk
```

### Sin instalar nada

Se puede compilar en un editor web (Overleaf o similar). Hay que subir la carpeta `memoria/` entera y elegir
**pdfLaTeX** como compilador; Biber se ejecuta automáticamente.

### VS Code

Extensión **LaTeX Workshop**: abrir `main.tex` y guardar compila solo. `Ctrl+Alt+V` muestra el PDF.

## Estructura

| Carpeta | Contenido |
|---|---|
| `main.tex` | Preámbulo, portada, índices y orden de las secciones |
| `secciones/` | Texto de cada sección (responsable en la cabecera de cada fichero) |
| `algoritmos/` | Pseudocódigo, un algoritmo por fichero |
| `figuras/` | Figuras TikZ, una por fichero; `estilos.tex` tiene los estilos comunes |
| `tablas/` | Tablas, una por fichero |
| `listados/` | Ejemplos de entrada y salida en JSON |
| `imagenes/` | Logo y grafos generados con `herramientas/visualizar_grafo.py` |
| `Referencias.bib` | Bibliografía |

## Normas

- **Notación**: se define en `main.tex` y se usa siempre la macro, nunca a mano:
  `\Cota` (la cota B), `\ProblemaSAT`, `\ProblemaVC`, `\Reduce` (≤ₚ), `\Negado{x}_1` (x̄₁).
  Vértices de cláusula `a_{j,k}`, literales `\ell_{j,k}`, cláusulas `c_j`, fórmula `C`.
- **Referencias cruzadas** con `\label` y `\ref`, nunca "la Sección 3" escrito a mano: si se reordena, se rompe.
- **Citas** con `\parencite{clave}` o `\textcite{clave}`; la clave está en `Referencias.bib`.
- **Comillas y guiones en código**: `\texttt{"-x1"}` funciona; para dos guiones seguidos hay que escribir
  `-{}-` (`\texttt{-{}-help}`), si no LaTeX los convierte en un guion largo.
- **Regenerar los grafos** si cambia la salida del programa (desde la raíz del repo):
  ```bash
  python3 herramientas/visualizar_grafo.py instancias/salidas/ejemplo-garey-johnson.json \
      memoria/imagenes/grafo-garey-johnson.pdf --cobertura 0,2,4,6,9,10,11,13
  python3 herramientas/visualizar_grafo.py instancias/salidas/ejemplo-mediano.json \
      memoria/imagenes/grafo-mediano.pdf --cobertura 0,3,4,7,8,11,12,13,15,16,18,20,21,23,24,25,27
  ```
- **Tabla de resultados** (`tablas/resultados.tex`): si se añaden instancias válidas, regenerar los datos con
  ```bash
  python3 herramientas/comprobar_equivalencia.py build/reduccion --instancias instancias/entradas/{ejemplo,limite}-*.json
  ```