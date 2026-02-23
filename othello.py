import sys
import random


def inicializar_partida(archivo, color_usuario, nivel):
    # cargamos datos del archivo
    tablero, turno_actual = cargar_tablero(archivo)
    
    # validamos carga
    if not tablero:
        return None

    # definimos el color del rival
    color_pc = "B" if color_usuario == "N" else "N"

    #  creamos nuestra estructura
    partida = {
        "tablero": tablero,
        "turno": turno_actual,
        "humano": color_usuario,
        "pc": color_pc,
        "nivel": nivel,
        "pases": 0,          # Contador para detectar bloqueo mutuo
    }
    
    return partida



def cargar_tablero(nombre_archivo):
    tablero = []
    turno = ''
    
    try:
        with open(nombre_archivo, 'r') as f:
            for i in range(8):
                linea = f.readline()
                
                # eliminamos el '\n'
                linea_limpia = linea.strip() 
                
                # convertimos el string en lista
                fila_lista = list(linea_limpia) 
                
                tablero.append(fila_lista)
            
            # Leemos el turno
            linea_turno = f.readline()
            if linea_turno:
                turno = linea_turno.strip()
                
    except FileNotFoundError:
        print(f"Error: No se encontró el archivo {nombre_archivo}")
        return None, None

    return tablero, turno


def imprimir_tablero(tablero):
    print("  A B C D E F G H")
    for i in range(8):
        print(i + 1, end="")
        for j in range(8):
            # Si el valor es "X" (vacío), mostramos "_". De lo contrario, mostramos el color (N o B).
            simbolo = "_" if tablero[i][j] == "X" else tablero[i][j]
            print(f" {simbolo}", end="")
        print()




def contar_y_voltear(tablero, fila, col, df, dc, color, solo_simular):

    rival = "B" if color == "N" else "N"
    f, c = fila + df, col + dc
    fichas_a_voltear = []

    # avanzar mientras haya fihcas del rival y nos mantengamos dentro de los limites
    while 0 <= f < 8 and 0 <= c < 8 and tablero[f][c] == rival:
        fichas_a_voltear.append((f, c))
        f += df
        c += dc
    
    # verificar flanqueo efectivo si se termina con ficha propia
    if len(fichas_a_voltear) > 0 and 0 <= f < 8 and 0 <= c < 8 and tablero[f][c] == color:
        if not solo_simular:
            # en caso de que no sea simulacion volteamos las fichas
            for vf, vc in fichas_a_voltear:
                tablero[vf][vc] = color
        return len(fichas_a_voltear)
    
    return 0






def procesar_jugada(tablero, jugada, color, solo_simular=False):
    # convertimos la jugada a mayusculas para aceptar jugadas donde se pase una letra en minuscula
    jugada = jugada.upper()

    if len(jugada) != 2: return 0
    f = ord(jugada[1]) - ord("1")
    c = ord(jugada[0]) - ord("A")

    # verificamos limites y casilla libre
    if not (0 <= f < 8 and 0 <= c < 8) or tablero[f][c] != "X":
        return 0

    direcciones = [(0,1),(0,-1),(1,0),(-1,0),(1,1),(1,-1),(-1,1),(-1,-1)]
    total_capturadas = 0

    for df, dc in direcciones:
        # llamamos a la función auxiliar
        total_capturadas += contar_y_voltear(tablero, f, c, df, dc, color, solo_simular)

    if total_capturadas > 0:
        if not solo_simular:
            tablero[f][c] = color
        return total_capturadas
    
    return 0







def coordenadas_a_string(i, j):
    fila = str(i+1)
    columna = chr(ord('A') + j)
    return columna + fila


def obtener_movimientos_validos(tablero, color):
    # analizamos todos los posibles movimientos validos junto con el total de puntaje de cada uno (fichas volteadas)
    movimientos = []
    for i in range(8):
        for j in range(8):
            if tablero[i][j] == "X":
                jugada_str = coordenadas_a_string(i, j)
                # Llamamos a la función indicando que solo queremos simular
                puntaje = procesar_jugada(tablero, jugada_str, color, True)
                if puntaje > 0:
                    movimientos.append((jugada_str, puntaje))
    return movimientos




def obtener_jugada_pc(movimientos_validos, nivel):
    if not movimientos_validos:
        return None

    # elegimos la jugada de forma aleatoria
    if nivel == 0:
        return random.choice(movimientos_validos)[0]
    # elegimos la mejor jugada posible
    else:
        max_puntaje = max(m[1] for m in movimientos_validos)
        mejores_jugadas = [m[0] for m in movimientos_validos if m[1] == max_puntaje]
        return random.choice(mejores_jugadas) # elejimos al azar si varias tienen max puntaje



def determinar_ganador(tablero):
    # sumamos fichas blancas y negras
    fichas_B = sum(fila.count('B') for fila in tablero)
    fichas_N = sum(fila.count('N') for fila in tablero)

    # retornamos resultados
    ganador = 'E'
    if fichas_B > fichas_N:
        ganador = 'B'
    elif fichas_N > fichas_B:
        ganador = 'N'
        
    return ganador, fichas_B, fichas_N


def validar_tablero(tablero):
    if len(tablero) != 8:
        return False
    for fila in tablero:
        if len(fila) != 8:
            return False
        for c in fila:
            if c not in ["X", "N", "B"]:
                return False
    return True



def obtener_input_humano(tablero, color):

    inválida = True

    while inválida:
        entrada = input(f"Jugador {color}, ingresa tu jugada (ej: D3): ").upper()

        # intento de pase
        if not entrada:
            print("No puedes pasar el turno voluntariamente. Tienes movimientos posibles.")
            continue

        #  validacion de formato
        if len(entrada) != 2:
            print("Error: Formato inválido. Debe ser LetraNumero (ej: D3).")
            continue

        # validamos movimiento valido
        # Usamos solo_simular=True para ver si es válida sin mover nada
        capturas = procesar_jugada(tablero, entrada, color, solo_simular=True)
        
        if capturas > 0:
            inválida = False
        else:
            print("Error: Jugada inválida (casilla ocupada o no flanquea). Intenta de nuevo.")
    # retornamos la jugada validada    
    return entrada    
    




def ejecutar_turno(partida):
    print(f"\nTurno actual: {partida['turno']}")
    imprimir_tablero(partida["tablero"])

    # obtenemos todos los posibles movimientos del turno
    movimientos = obtener_movimientos_validos(partida["tablero"], partida["turno"])

    # si no puede mover debemos pasar
    if not movimientos:
        print(f"--> El jugador {partida['turno']} NO tiene movimientos válidos y PASA.")
        partida["pases"] += 1
        
        # si se paso 2 veces es porque ya nadie puede jugar
        if partida["pases"] >= 2:
            return False 
    else:
        partida["pases"] = 0 # reset de pases
                
                
        # juega el ususario
        if partida["turno"] == partida["humano"]:
            jugada = obtener_input_humano(partida["tablero"], partida["turno"]) 
            procesar_jugada(partida["tablero"], jugada, partida["turno"])
        # juega la pc
        else:
            jugada = obtener_jugada_pc(movimientos, partida["nivel"])
            print(f"La PC eligio: {jugada}")
            procesar_jugada(partida["tablero"], jugada, partida["turno"])

    # Cambio de turno
    partida["turno"] = partida["pc"] if partida["turno"] == partida["humano"] else partida["humano"]
    return True # el juego sigue





def mostrar_resultados_finales(partida):
    ganador, b, n = determinar_ganador(partida["tablero"])
    print("-" * 30)
    print(f"Recuento Final -> Blancas: {b} | Negras: {n}")
    if ganador == 'B': print("¡Ganan las BLANCAS!")
    elif ganador == 'N': print("¡Ganan las NEGRAS!")
    else: print("¡EMPATE!")



def main():

    # verificamos argumentos validos
    if len(sys.argv) != 4:
        print("formato valido: python othello.py <archivo> <color> <nivel>")
        return

    archivo = sys.argv[1]
    color_usuario = sys.argv[2].upper()

    # validamos color
    if color_usuario not in ['B', 'N']:
        print("Error: El color debe ser 'B' (Blancas) o 'N' (Negras).")
        return

    # validamos el nivel 
    try:
        nivel = int(sys.argv[3])
        if nivel not in [0, 1]:
            raise ValueError
    except ValueError:
        print("Error: El nivel debe ser 0 o 1.")
        return

  
    
    # inicializamos partida
    partida = inicializar_partida(archivo, color_usuario, nivel)
    
    if not partida: # Si falló la carga
        return

    #validamos integridad del tablero y el turno
    if not validar_tablero(partida["tablero"]) or partida["turno"] not in ['B', 'N']:
        print("Error: Tablero o turno inválido.")
        return

    print("INICIO DEL JUEGO")
    print(f"Humano: {partida['humano']} | PC: {partida['pc']} (Nivel {partida['nivel']})")      



    # bucle de turnos
    juego_sigue = True
    while juego_sigue:
        juego_sigue = ejecutar_turno(partida)

    # fin del Juego
    mostrar_resultados_finales(partida)


if __name__ == "__main__":
    main()