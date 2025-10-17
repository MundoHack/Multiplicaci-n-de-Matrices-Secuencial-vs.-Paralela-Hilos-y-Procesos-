import os
import subprocess
import matplotlib.pyplot as plt

# --- CONFIGURACIÓN ---
ruta_carpeta = "."   # Carpeta actual
num_ejecuciones = 15   # veces que se repite cada prueba
lista_procesadores = [2, 4, 8, 16]  # hilos/procesos
lista_dimensiones = [100, 500, 800, 1000, 3000]  # dimensiones de matrices
# --- FIN DE CONFIGURACIÓN ---

archivos_c = {
    "secuencial": "secuencial.c",
    "hilos": "hilos.c",
    "procesos": "procesos2.c"
}
ejecutables = {
    "secuencial": "secuencial_exec",
    "hilos": "hilos_exec",
    "procesos": "procesos_exec"
}

def compilar_codigo(nombre_fuente, nombre_ejecutable):
    ruta_fuente = os.path.join(ruta_carpeta, nombre_fuente)
    ruta_ejecutable = os.path.join(ruta_carpeta, nombre_ejecutable)
    comando = ["gcc", ruta_fuente, "-o", ruta_ejecutable]
    if "hilos" in nombre_fuente:
        comando.append("-pthread")

    print(f"Compilando {nombre_fuente}...")
    resultado = subprocess.run(comando, capture_output=True, text=True)
    if resultado.returncode != 0:
        print("Error de compilación:", resultado.stderr)
        return False
    return True

def ejecutar_y_medir(nombre_ejecutable, dimension, extra_arg=None):
    ruta_ejecutable = os.path.join(ruta_carpeta, nombre_ejecutable)
    comando = [ruta_ejecutable, str(dimension)]
    if extra_arg:
        comando.append(str(extra_arg))
    try:
        resultado = subprocess.run(
            comando,
            capture_output=True,
            text=True,
            check=True,
            cwd=ruta_carpeta
        )
        # Se espera que el programa imprima solo el tiempo en microsegundos
        salida = resultado.stdout.strip()
        return float(salida) / 1_000_000.0  # convertir a segundos
    except Exception as e:
        print(f"Error ejecutando {nombre_ejecutable}: {e}")
        return None

def promedio_tiempo(nombre_exec, dimension, extra_arg=None):
    tiempos = []
    for i in range(num_ejecuciones):
        t = ejecutar_y_medir(nombre_exec, dimension, extra_arg)
        if t is not None:
            tiempos.append(t)
    return sum(tiempos) / len(tiempos) if tiempos else None

def main():
    # Compilar
    for key, val in archivos_c.items():
        if not compilar_codigo(val, ejecutables[key]):
            return

    # Resultados: { "hilos": {2:[..],4:[..]}, "procesos":{2:[..]} }
    resultados = {"hilos": {p: [] for p in lista_procesadores},
                  "procesos": {p: [] for p in lista_procesadores}}

    # Bucle por dimensión
    for N in lista_dimensiones:
        print(f"\n--- Dimensión {N} ---")

        # tiempo secuencial
        Tseq = promedio_tiempo(ejecutables["secuencial"], N)
        if Tseq is None:
            print("Error en secuencial")
            return
        print(f"Secuencial promedio = {Tseq:.4f} s")

        # Hilos y procesos
        for p in lista_procesadores:
            for key in ["hilos", "procesos"]:
                promedio = promedio_tiempo(ejecutables[key], N, p)
                if promedio is not None and promedio > 0:
                    speedup = Tseq / promedio
                    resultados[key][p].append(speedup)
                    print(f"{key.capitalize()} con {p}: {promedio:.4f} s -> Sp {speedup:.2f}")
                else:
                    resultados[key][p].append(0)

    # === Graficar ===
    fig, ax = plt.subplots(figsize=(8,6))

    # Graficar speedup con hilos (línea sólida)
    for p in lista_procesadores:
        ax.plot(lista_dimensiones, resultados["hilos"][p],
                marker='o', linestyle='-', label=f"{p} Hilos")

    # Graficar speedup con procesos (línea punteada)
    for p in lista_procesadores:
        ax.plot(lista_dimensiones, resultados["procesos"][p],
                marker='o', linestyle='--', label=f"{p} Procesos")

    # Configuración de la gráfica
    ax.set_xlabel("Dimensión de la matriz (N)")
    ax.set_ylabel("Speed-Up (Sp)")
    ax.set_title("Speed-Up vs Dimensión de la matriz")
    ax.legend()
    ax.grid(True, linestyle='--', alpha=0.7)

    plt.tight_layout()
    plt.savefig("speedup_dimensiones.png")
    print("Gráfica guardada en speedup_dimensiones.png")
    plt.show()

if __name__ == "__main__":
    main()
