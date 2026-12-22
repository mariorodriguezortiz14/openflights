import csv
import math


def haversine(lat1, lon1, lat2, lon2):
    """Calcula la distancia en kilómetros entre dos coordenadas geográficas."""
    R = 6371.0
    phi1, phi2 = math.radians(lat1), math.radians(lat2)
    dphi = math.radians(lat2 - lat1)
    dlambda = math.radians(lon2 - lon1)

    a = (
        math.sin(dphi / 2) ** 2
        + math.cos(phi1) * math.cos(phi2) * math.sin(dlambda / 2) ** 2
    )
    c = 2 * math.atan2(math.sqrt(a), math.sqrt(1 - a))
    return R * c


def cargar_coordenadas(ruta_aeropuertos):
    """Carga un diccionario {IATA: (lat, lon)} desde airports.dat."""
    aeropuertos = {}
    with open(ruta_aeropuertos, mode="r", encoding="utf-8") as f:
        lector = csv.reader(f)
        for fila in lector:
            if len(fila) < 8:
                continue
            iata = fila[4].strip()
            if iata == r"\N" or len(iata) != 3:
                continue
            try:
                aeropuertos[iata] = (float(fila[6]), float(fila[7]))
            except ValueError:
                continue
    return aeropuertos


def generar_grafo_real(ruta_vuelos, aeropuertos, ruta_salida):
    """Cruza routes.dat con las coordenadas y genera ORIGEN DESTINO DISTANCIA."""
    aristas_unicas = set()
    rutas_omitidas = 0

    with open(ruta_vuelos, mode="r", encoding="utf-8") as f:
        lector = csv.reader(f)
        for fila in lector:
            if len(fila) < 5:
                continue
            origen = fila[2].strip()
            destino = fila[4].strip()

            # Omitimos si es un vuelo hacia sí mismo o si falta alguno en airports.dat
            if (
                origen == destino
                or origen not in aeropuertos
                or destino not in aeropuertos
            ):
                rutas_omitidas += 1
                continue

            aristas_unicas.add((origen, destino))

    with open(ruta_salida, mode="w", encoding="utf-8") as f:
        for origen, destino in sorted(aristas_unicas):
            lat1, lon1 = aeropuertos[origen]
            lat2, lon2 = aeropuertos[destino]
            dist = int(round(haversine(lat1, lon1, lat2, lon2)))
            f.write(f"{origen} {destino} {dist}\n")

    print(f"Aristas únicas generadas: {len(aristas_unicas)}")
    print(f"Rutas omitidas (sin coordenadas o inválidas): {rutas_omitidas}")


if __name__ == "__main__":
    archivo_aeropuertos = "airports.dat"
    archivo_rutas = "routes.dat"
    archivo_salida = "vuelos_grafo.txt"

    coords = cargar_coordenadas(archivo_aeropuertos)
    print(f"Aeropuertos cargados: {len(coords)}")

    generar_grafo_real(archivo_rutas, coords, archivo_salida)
    print(f"Archivo listo en: {archivo_salida}")
