#!/usr/bin/env python3
"""
Universidad de La Laguna
Escuela Superior de Ingeniería y Tecnología
Grado en Ingeniería Informática
Asignatura: Complejidad Computacional
Curso: 4º
Práctica 4: Reducción polinomial de 3SAT a Vertex Cover

@author Álvaro Pérez Ramos - alu0101574042@ull.edu.es
@date 26/11/2026
@file visualizar_grafo.py
@brief Dibuja como imagen el grafo de una instancia de Vertex Cover generada
por el programa (formato de docs/formato.md).

Genera un fichero DOT de Graphviz con la disposición de Garey y Johnson
(Figura 3.3): los vértices de variable en una fila superior, por parejas
x / -x, y los triángulos de cláusula debajo. Si Graphviz está instalado,
lo convierte además en PNG, SVG o PDF según la extensión de la salida.

Uso:
  python3 herramientas/visualizar_grafo.py <salida_vc.json> <imagen.{png,svg,pdf,dot}>
          [--cobertura 0,2,4,7,8,9,11]

Con --cobertura se resaltan los vértices indicados y se comprueba si forman
una cobertura de tamaño menor o igual que B.
"""

import argparse
import json
import shutil
import subprocess
import sys
from pathlib import Path

# Separaciones de la disposición, en pulgadas (unidad de Graphviz).
SEPARACION_VARIABLES = 1.0
SEPARACION_ENTRE_PAREJAS = 0.5  # Hueco extra entre x_i / -x_i y la variable siguiente.
SEPARACION_MINIMA_CLAUSULAS = 2.0
ALTURA_FILA_VARIABLES = 0.0
ALTURA_VERTICE_SUPERIOR_TRIANGULO = -2.2
ALTURA_BASE_TRIANGULO = -3.2
SEMIANCHO_TRIANGULO = 0.6

FORMATOS_IMAGEN = {".png", ".svg", ".pdf"}


class ErrorVisualizacion(Exception):
    """El fichero de entrada no es una instancia de Vertex Cover válida."""


def leer_instancia(ruta_instancia):
    """
    Lee y comprueba la instancia de Vertex Cover generada por el programa.

    @param ruta_instancia Ruta del fichero JSON de salida del programa.
    @return Diccionario con los campos "B", "vertices" y "aristas".
    @throw ErrorVisualizacion Si el fichero no existe, no es JSON o no tiene
           el formato de docs/formato.md.
    """
    try:
        with open(ruta_instancia, encoding="utf-8") as fichero_instancia:
            instancia = json.load(fichero_instancia)
    except OSError as error_fichero:
        raise ErrorVisualizacion(f"No se puede leer \"{ruta_instancia}\": {error_fichero}")
    except json.JSONDecodeError as error_json:
        raise ErrorVisualizacion(f"\"{ruta_instancia}\" no es un JSON válido: {error_json}")

    if not isinstance(instancia, dict) or instancia.get("problema") != "VERTEX_COVER":
        raise ErrorVisualizacion("El fichero no es una instancia de VERTEX_COVER")
    for campo_obligatorio in ("B", "vertices", "aristas"):
        if campo_obligatorio not in instancia:
            raise ErrorVisualizacion(f"Falta el campo \"{campo_obligatorio}\"")

    numero_vertices = len(instancia["vertices"])
    for posicion, vertice in enumerate(instancia["vertices"]):
        if vertice.get("id") != posicion:
            raise ErrorVisualizacion(f"El vértice de la posición {posicion} no tiene id {posicion}")
    for extremo_origen, extremo_destino in instancia["aristas"]:
        if not (0 <= extremo_origen < numero_vertices and 0 <= extremo_destino < numero_vertices):
            raise ErrorVisualizacion(
                f"Arista [{extremo_origen}, {extremo_destino}] fuera de rango")
    return instancia


def calcular_posiciones(vertices):
    """
    Calcula la posición de cada vértice con la disposición de Garey y Johnson.

    @param vertices Lista de vértices de la instancia.
    @return Diccionario id -> (x, y) en pulgadas.
    """
    vertices_variable = [vertice for vertice in vertices if vertice["tipo"] == "variable"]
    vertices_por_clausula = {}
    for vertice in vertices:
        if vertice["tipo"] == "clausula":
            vertices_por_clausula.setdefault(vertice["clausula"], []).append(vertice)

    numero_variables = len(vertices_variable) // 2
    ancho_variables = (max(len(vertices_variable) - 1, 0) * SEPARACION_VARIABLES
                       + max(numero_variables - 1, 0) * SEPARACION_ENTRE_PAREJAS)
    numero_clausulas = len(vertices_por_clausula)
    separacion_clausulas = SEPARACION_MINIMA_CLAUSULAS
    if numero_clausulas > 1:
        separacion_clausulas = max(SEPARACION_MINIMA_CLAUSULAS,
                                   ancho_variables / (numero_clausulas - 1))
    ancho_clausulas = max(numero_clausulas - 1, 0) * separacion_clausulas
    ancho_total = max(ancho_variables, ancho_clausulas)

    posiciones = {}
    # Fila superior: x1, -x1, x2, -x2, ... centrada en el ancho total.
    margen_variables = (ancho_total - ancho_variables) / 2
    for orden, vertice in enumerate(vertices_variable):
        pareja = orden // 2
        posiciones[vertice["id"]] = (
            margen_variables + orden * SEPARACION_VARIABLES + pareja * SEPARACION_ENTRE_PAREJAS,
            ALTURA_FILA_VARIABLES)

    # Triángulos: el primer literal arriba y los otros dos en la base.
    margen_clausulas = (ancho_total - ancho_clausulas) / 2
    for orden, indice_clausula in enumerate(sorted(vertices_por_clausula)):
        centro_triangulo = margen_clausulas + orden * separacion_clausulas
        vertice_superior, vertice_izquierdo, vertice_derecho = vertices_por_clausula[indice_clausula]
        posiciones[vertice_superior["id"]] = (centro_triangulo, ALTURA_VERTICE_SUPERIOR_TRIANGULO)
        posiciones[vertice_izquierdo["id"]] = (centro_triangulo - SEMIANCHO_TRIANGULO,
                                               ALTURA_BASE_TRIANGULO)
        posiciones[vertice_derecho["id"]] = (centro_triangulo + SEMIANCHO_TRIANGULO,
                                             ALTURA_BASE_TRIANGULO)
    return posiciones


def clasificar_arista(vertice_origen, vertice_destino):
    """
    Indica a qué componente de la reducción pertenece una arista.

    @param vertice_origen Vértice de un extremo.
    @param vertice_destino Vértice del otro extremo.
    @return "variable", "triangulo" o "comunicacion".
    """
    tipos = {vertice_origen["tipo"], vertice_destino["tipo"]}
    if tipos == {"variable"}:
        return "variable"
    if tipos == {"clausula"}:
        return "triangulo"
    return "comunicacion"


def escapar_dot(texto):
    """
    Escapa un texto para usarlo dentro de una cadena entre comillas de DOT.

    Los nombres de variable pueden contener comillas o barras invertidas
    (ver instancias/entradas/limite-nombres-escapados.json); sin escapar,
    cierran la cadena antes de tiempo y Graphviz da un error de sintaxis.

    @param texto Texto original, por ejemplo el literal de un vértice.
    @return El texto con las barras invertidas y las comillas escapadas.
    """
    return texto.replace("\\", "\\\\").replace('"', '\\"')


def generar_dot(instancia, cobertura):
    """
    Genera el texto DOT del grafo.

    @param instancia Instancia de Vertex Cover leída con leer_instancia.
    @param cobertura Conjunto de ids de vértices que se resaltan (puede estar vacío).
    @return Texto DOT, para dibujar con el motor neato de Graphviz.
    """
    vertices = instancia["vertices"]
    posiciones = calcular_posiciones(vertices)
    estilo_por_tipo_arista = {
        "variable": 'color="black", penwidth=2',
        "triangulo": 'color="gray40"',
        "comunicacion": 'color="steelblue", style=dashed',
    }

    titulo = f"Instancia de Vertex Cover: |V| = {len(vertices)}, |E| = {len(instancia['aristas'])}, B = {instancia['B']}"
    if cobertura:
        titulo += f"\\nCobertura resaltada: {len(cobertura)} vértices"

    lineas_dot = [
        "graph InstanciaVC {",
        f'  label="{titulo}"; labelloc=t; fontname="Helvetica";',
        '  node [fontname="Helvetica", fontsize=11, style=filled, width=0.55, fixedsize=true];',
        "  splines=true;",
    ]
    for vertice in vertices:
        coordenada_x, coordenada_y = posiciones[vertice["id"]]
        if vertice["tipo"] == "variable":
            etiqueta = escapar_dot(vertice["literal"])
            forma_y_color = 'shape=box, fillcolor="lightblue"'
        else:
            etiqueta = f"{escapar_dot(vertice['literal'])}\\nC{vertice['clausula']}"
            forma_y_color = 'shape=circle, fillcolor="lightyellow"'
        if vertice["id"] in cobertura:
            forma_y_color += ', fillcolor="orange", penwidth=2'
        lineas_dot.append(
            f'  v{vertice["id"]} [label="{etiqueta}", xlabel="{vertice["id"]}", {forma_y_color}, '
            f'pos="{coordenada_x:.2f},{coordenada_y:.2f}!"];')
    for extremo_origen, extremo_destino in instancia["aristas"]:
        tipo_arista = clasificar_arista(vertices[extremo_origen], vertices[extremo_destino])
        lineas_dot.append(f"  v{extremo_origen} -- v{extremo_destino} "
                          f"[{estilo_por_tipo_arista[tipo_arista]}];")
    lineas_dot.append("}")
    return "\n".join(lineas_dot) + "\n"


def comprobar_cobertura(instancia, cobertura):
    """
    Informa de si los vértices indicados forman una cobertura de tamaño <= B.

    @param instancia Instancia de Vertex Cover.
    @param cobertura Conjunto de ids de vértices.
    @return Texto con el resultado de la comprobación.
    """
    aristas_sin_cubrir = [
        (extremo_origen, extremo_destino)
        for extremo_origen, extremo_destino in instancia["aristas"]
        if extremo_origen not in cobertura and extremo_destino not in cobertura
    ]
    if aristas_sin_cubrir:
        return f"NO es una cobertura: {len(aristas_sin_cubrir)} aristas sin cubrir, p. ej. {list(aristas_sin_cubrir[0])}"
    if len(cobertura) > instancia["B"]:
        return f"Es una cobertura, pero de tamaño {len(cobertura)} > B = {instancia['B']}"
    return f"Es una cobertura de tamaño {len(cobertura)} <= B = {instancia['B']}"


def leer_cobertura(texto_cobertura, numero_vertices):
    """
    Convierte la lista de ids de la opción --cobertura en un conjunto.

    @param texto_cobertura Ids separados por comas, p. ej. "0,2,4".
    @param numero_vertices Número de vértices de la instancia.
    @return Conjunto de ids.
    @throw ErrorVisualizacion Si algún id no es un entero válido.
    """
    if not texto_cobertura:
        return set()
    try:
        cobertura = {int(texto_id) for texto_id in texto_cobertura.split(",")}
    except ValueError:
        raise ErrorVisualizacion("--cobertura debe ser una lista de enteros separados por comas")
    ids_fuera_de_rango = sorted(id_vertice for id_vertice in cobertura
                                if not 0 <= id_vertice < numero_vertices)
    if ids_fuera_de_rango:
        raise ErrorVisualizacion(f"Vértices de --cobertura fuera de rango: {ids_fuera_de_rango}")
    return cobertura


def main():
    """Procesa los argumentos, genera el DOT y, si se pide, la imagen."""
    analizador = argparse.ArgumentParser(
        description="Dibuja el grafo de una instancia de Vertex Cover (docs/formato.md).")
    analizador.add_argument("instancia", help="Fichero JSON de salida del programa")
    analizador.add_argument("imagen", help="Fichero de salida: .png, .svg, .pdf o .dot")
    analizador.add_argument("--cobertura", help="Ids de vértices a resaltar, separados por comas")
    argumentos = analizador.parse_args()

    try:
        instancia = leer_instancia(argumentos.instancia)
        cobertura = leer_cobertura(argumentos.cobertura, len(instancia["vertices"]))
        texto_dot = generar_dot(instancia, cobertura)
        ruta_imagen = Path(argumentos.imagen)
        extension = ruta_imagen.suffix.lower()

        if extension == ".dot":
            ruta_imagen.write_text(texto_dot, encoding="utf-8")
        elif extension in FORMATOS_IMAGEN:
            if shutil.which("neato") is None:
                raise ErrorVisualizacion(
                    "Graphviz no está instalado (sudo apt install graphviz). "
                    "Use una salida .dot para generar solo el fichero DOT.")
            subprocess.run(["neato", f"-T{extension[1:]}", "-o", str(ruta_imagen)],
                           input=texto_dot, text=True, check=True)
        else:
            raise ErrorVisualizacion("La salida debe terminar en .png, .svg, .pdf o .dot")

        print(f"Generado: {ruta_imagen}")
        if cobertura:
            print(comprobar_cobertura(instancia, cobertura))
    except ErrorVisualizacion as error_visualizacion:
        print(f"Error: {error_visualizacion}", file=sys.stderr)
        sys.exit(1)
    except subprocess.CalledProcessError:
        print("Error: Graphviz no ha podido generar la imagen", file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()