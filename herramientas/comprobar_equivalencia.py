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
@file comprobar_equivalencia.py
@brief Comprueba la corrección de la reducción sobre fórmulas aleatorias.

Para cada fórmula de 3SAT generada al azar, ejecuta el programa y comprueba
por fuerza bruta la equivalencia que demuestra la reducción:

    la fórmula es satisfacible  <=>  el grafo tiene una cobertura de tamaño <= B

Las fórmulas son pequeñas (1 o 2 variables y entre 2 y 6 cláusulas) para que
la fuerza bruta sea rápida y para que salgan también fórmulas insatisfacibles:
con pocas variables y muchas cláusulas es fácil que ninguna asignación sirva.

Uso:
  python3 herramientas/comprobar_equivalencia.py ./build/reduccion [--formulas 80] [--semilla 7]

Termina con código 0 si todas las fórmulas cumplen la equivalencia y con
código 1 si alguna falla (o si el programa falla), para poder usarlo en CTest.
"""

import argparse
import itertools
import json
import random
import subprocess
import sys
import tempfile
from pathlib import Path

MAXIMO_VARIABLES = 2
MINIMO_CLAUSULAS = 2
MAXIMO_CLAUSULAS = 6
LITERALES_POR_CLAUSULA = 3


def es_satisfacible(numero_variables, clausulas):
    """
    Comprueba por fuerza bruta si alguna asignación satisface la fórmula.

    @param numero_variables Número de variables de la fórmula.
    @param clausulas Lista de cláusulas; cada literal es un entero con signo
           (k es x_k y -k es su negación, con k desde 1).
    @return True si la fórmula es satisfacible.
    """
    for asignacion in itertools.product([False, True], repeat=numero_variables):
        if all(any(asignacion[abs(literal) - 1] == (literal > 0) for literal in clausula)
               for clausula in clausulas):
            return True
    return False


def tiene_cobertura(aristas, cota):
    """
    Comprueba si existe una cobertura de vértices de tamaño menor o igual que la cota.

    Ramificación sobre una arista sin cubrir: alguno de sus dos extremos tiene
    que estar en la cobertura, así que se prueban ambos. El coste es O(2^cota),
    asumible para las fórmulas pequeñas de este script.
    @param aristas Lista de aristas como tuplas (u, v).
    @param cota Tamaño máximo permitido de la cobertura.
    @return True si existe una cobertura de tamaño <= cota.
    """
    if not aristas:
        return True
    if cota == 0:
        return False
    extremo_origen, extremo_destino = aristas[0]
    return (tiene_cobertura([arista for arista in aristas if extremo_origen not in arista],
                            cota - 1) or
            tiene_cobertura([arista for arista in aristas if extremo_destino not in arista],
                            cota - 1))


def generar_formula(generador):
    """
    Genera una fórmula de 3SAT aleatoria pequeña.

    @param generador Generador de números aleatorios (random.Random).
    @return Tupla (numero_variables, clausulas) con literales como enteros con signo.
    """
    numero_variables = generador.randint(1, MAXIMO_VARIABLES)
    numero_clausulas = generador.randint(MINIMO_CLAUSULAS, MAXIMO_CLAUSULAS)
    clausulas = [
        [generador.choice([1, -1]) * generador.randint(1, numero_variables)
         for _ in range(LITERALES_POR_CLAUSULA)]
        for _ in range(numero_clausulas)
    ]
    return numero_variables, clausulas


def formula_a_json(numero_variables, clausulas):
    """
    Convierte la fórmula al formato de entrada de docs/formato.md.

    @param numero_variables Número de variables.
    @param clausulas Cláusulas con literales como enteros con signo.
    @return Diccionario listo para escribir como JSON.
    """
    nombres_variables = [f"x{indice + 1}" for indice in range(numero_variables)]

    def literal_a_texto(literal):
        return ("-" if literal < 0 else "") + nombres_variables[abs(literal) - 1]

    return {
        "problema": "3SAT",
        "variables": nombres_variables,
        "clausulas": [[literal_a_texto(literal) for literal in clausula]
                      for clausula in clausulas],
    }


def main():
    """Genera las fórmulas, ejecuta el programa y comprueba la equivalencia."""
    analizador = argparse.ArgumentParser(
        description="Comprueba que la reducción 3SAT -> VC conserva la respuesta.")
    analizador.add_argument("programa", help="Ruta del ejecutable (p. ej. ./build/reduccion)")
    analizador.add_argument("--formulas", type=int, default=80,
                            help="Número de fórmulas aleatorias (por defecto 80)")
    analizador.add_argument("--semilla", type=int, default=7,
                            help="Semilla aleatoria, para que el resultado sea reproducible")
    argumentos = analizador.parse_args()

    generador = random.Random(argumentos.semilla)
    numero_satisfacibles = 0
    numero_fallos = 0

    with tempfile.TemporaryDirectory() as directorio_temporal:
        ruta_entrada = Path(directorio_temporal) / "entrada.json"
        ruta_salida = Path(directorio_temporal) / "salida.json"

        for numero_formula in range(argumentos.formulas):
            if numero_formula == 0:
                # Caso insatisfacible garantizado: (x1 v x1 v x1) ^ (-x1 v -x1 v -x1).
                numero_variables, clausulas = 1, [[1, 1, 1], [-1, -1, -1]]
            else:
                numero_variables, clausulas = generar_formula(generador)

            ruta_entrada.write_text(json.dumps(formula_a_json(numero_variables, clausulas)),
                                    encoding="utf-8")
            ruta_salida.unlink(missing_ok=True)
            ejecucion = subprocess.run([argumentos.programa, str(ruta_entrada), str(ruta_salida)],
                                       capture_output=True, text=True)
            if ejecucion.returncode != 0:
                print(f"El programa ha fallado con {clausulas}: {ejecucion.stderr.strip()}",
                      file=sys.stderr)
                sys.exit(1)

            instancia = json.loads(ruta_salida.read_text(encoding="utf-8"))
            satisfacible = es_satisfacible(numero_variables, clausulas)
            cobertura_acotada = tiene_cobertura(
                [tuple(arista) for arista in instancia["aristas"]], instancia["B"])
            numero_satisfacibles += satisfacible
            if satisfacible != cobertura_acotada:
                numero_fallos += 1
                print(f"FALLO: {clausulas} es {'satisfacible' if satisfacible else 'insatisfacible'}"
                      f" pero la cobertura de tamaño <= {instancia['B']}"
                      f" {'no existe' if satisfacible else 'existe'}", file=sys.stderr)

    numero_insatisfacibles = argumentos.formulas - numero_satisfacibles
    print(f"{argumentos.formulas} fórmulas ({numero_satisfacibles} satisfacibles, "
          f"{numero_insatisfacibles} insatisfacibles): {numero_fallos} fallos")
    sys.exit(1 if numero_fallos else 0)


if __name__ == "__main__":
    main()