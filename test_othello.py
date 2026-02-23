import othello 
import os


def test_coordenadas():
    print("Testeando conversiones")
    assert othello.coordenadas_a_string(0, 0) == "A1", "Error: (0,0) debería ser A1"
    assert othello.coordenadas_a_string(7, 7) == "H8", "Error: (7,7) debería ser H8"


def test_procesar_jugada():
    print("Testeando procesar jugadas")
    tablero = [["X"] * 8 for i in range(8)]
    tablero[3][3] = "B"
    tablero[4][4] = "B"
    tablero[3][4] = "N"
    tablero[4][3] = "N"
    
    assert othello.procesar_jugada(tablero, "D5", "N") == 0, "Error: la jugada no deberia ser valida ya que la casilla esta ocupada"
    assert othello.procesar_jugada(tablero, "C4", "B") == 0, "Error: la jugada no deberia ser valida ya que no existe flanqueo"
    assert othello.procesar_jugada(tablero, "D3", "N") == 1, "Error: la jugada deberia voltear 1 ficha"
    assert othello.procesar_jugada(tablero, "E3", "B") == 1, "Error: la jugada deberia voltear 1 ficha"


def test_movimientos_validos():
    print("Testeando movimientos validos")
    tablero = [["X"] * 8 for i in range(8)]
    tablero[3][3] = "B"
    tablero[4][4] = "B"
    tablero[3][4] = "N"
    tablero[4][3] = "N"

    movimientos = othello.obtener_movimientos_validos(tablero, "N")
    nombres_jugadas = [m[0] for m in movimientos]

    esperado = {"D3", "C4", "F5", "E6"}
    assert set(nombres_jugadas) == esperado, f"Error: Se esperaban {esperado}, se obtuvo {nombres_jugadas}"

def test_ia_nivel1():
    print("testeando ia nivel 1")
    jugadas_validas = [("E4", 3), ("D2", 3), ("C3", 6), ("A2", 1)]
    assert othello.obtener_jugada_pc(jugadas_validas, 1) == "C3", "Error: la jugada no fue la esperada" 
        
def test_bloqueo():
    print("Testeando caso ningun posible movimiento")
    # Tablero lleno de fichas 'B', con solo una casilla vacía en A1.
    # El jugador 'N' no puede mover porque no hay fichas rivales para flanquear.
    tablero_bloqueado = [["B"] * 8 for _ in range(8)]
    tablero_bloqueado[0][0] = "X" 

    movimientos_validos = othello.obtener_movimientos_validos(tablero_bloqueado, "N")
    
    assert movimientos_validos == [], f"Error: Se esperaba lista vacía, se obtuvo {movimientos_validos}"


def test_procesar_jugada_multiples_flanqueos():
    print("Testeando flanqueo múltiple en 3 direcciones")
    # Tablero configurado para que N en D3 flanquee 5 fichas en 3 direcciones
    
    tablero = [["X"] * 8 for _ in range(8)]
    tablero[3][3], tablero[4][3] = "B", "B" # D4, D5
    tablero[5][3] = "N"                     # D6 
    tablero[2][4], tablero[2][5] = "B", "B" # E3, F3
    tablero[2][6] = "N"                     # G3 
    tablero[3][2] = "B"                     # C4
    tablero[4][1] = "N"                     # B5 

    # N juega en D3 (2, 3). Debe flanquear 5 fichas.
    volteos_esperados = 5
    resultado = othello.procesar_jugada(tablero, "D3", "N")
    
    assert resultado == volteos_esperados, f"Error: La jugada en D3 deberia contar {volteos_esperados}, contó {resultado}"



def test_validar_tablero():
    print("Testeando validación de estructura de tablero")

    # Caso correcto: Un tablero perfecto
    tablero_valido = [["X"] * 8 for _ in range(8)]
    tablero_valido[3][3], tablero_valido[4][4] = "B", "B"
    tablero_valido[3][4], tablero_valido[4][3] = "N", "N"
    assert othello.validar_tablero(tablero_valido) == True, "Error: Un tablero de 8x8 con caracteres válidos debería retornar True"

    # Caso error: Faltan filas (tablero de 7x8)
    tablero_corto = [["X"] * 8 for _ in range(7)] 
    assert othello.validar_tablero(tablero_corto) == False, "Error: Tablero con menos de 8 filas debería retornar False"

    # Caso error: Faltan columnas en una fila específica
    tablero_columna_mal = [["X"] * 8 for _ in range(8)]
    tablero_columna_mal[0] = ["X"] * 7 # La primera fila tiene solo 7 elementos
    assert othello.validar_tablero(tablero_columna_mal) == False, "Error: Tablero con filas de longitud distinta a 8 debería retornar False"

    # Caso error: Caracteres inválidos 
    tablero_sucio = [["X"] * 8 for _ in range(8)]
    tablero_sucio[0][0] = "?" # Caracter invalido
    assert othello.validar_tablero(tablero_sucio) == False, "Error: Tablero con caracteres extraños debería retornar False"
    
    tablero_sucio[0][0] = "b" # Minúscula (se espera 'B' mayúscula)
    assert othello.validar_tablero(tablero_sucio) == False, "Error: Tablero con minúsculas debería ser inválido"





def test_determinar_ganador():
    print("Testeando cálculo de ganador")
    
    # caso 1: Ganan Negras
    # Creamos tablero vacío y ponemos 3 Negras y 1 Blanca
    tablero = [["X"] * 8 for _ in range(8)]
    tablero[0][0] = "N"
    tablero[0][1] = "N"
    tablero[0][2] = "N"
    tablero[7][7] = "B"
    
    ganador, b, n = othello.determinar_ganador(tablero)
    
    assert ganador == "N", "Error: Deberían ganar las Negras"
    assert n == 3 and b == 1, f"Error en conteo: se esperaba N=3, B=1. Se obtuvo N={n}, B={b}"

    # caso 2: Empate
    # Agregamos 2 blancas para igualar el conteo
    tablero[0][3] = "B" 
    tablero[0][4] = "B" 
    
    ganador, b, n = othello.determinar_ganador(tablero)
    assert ganador == "E", "Error: Debería ser Empate"
    assert b == n, "Error: Los contadores deberían ser iguales"


def test_inicializar_partida():
    print("Testeando inicialización de partida")
    
    # creamos un archivo temporal para la prueba
    nombre_archivo = "test_temp.txt"
    with open(nombre_archivo, "w") as f:
        # escribimos un tablero vacío
        for _ in range(8):
            f.write("XXXXXXXX\n")
        # escribimos el turno
        f.write("N\n")
    
    # simulamos que el usuario elige "B" y nivel 1
    partida = othello.inicializar_partida(nombre_archivo, "B", 1)
    
    # verificamos que el diccionario tenga todo lo que esperamos
    assert partida is not None, "Error: La partida no se creó (retornó None)"
    assert len(partida["tablero"]) == 8, "Error: El tablero no tiene 8 filas"
    assert partida["turno"] == "N", "Error: El turno debería ser N (leído del archivo)"
    assert partida["humano"] == "B", "Error: El humano debería ser B"
    assert partida["pc"] == "N", "Error: La PC debería ser N"
    assert partida["nivel"] == 1, "Error: El nivel no se guardó bien"
    assert partida["pases"] == 0, "Error: El contador de pases debe iniciar en 0"
    
    # borramos el archivo creado
    os.remove(nombre_archivo)
    





if __name__ == "__main__":
    # Ejecutamos las funciones de prueba
    test_coordenadas()
    test_procesar_jugada()
    test_movimientos_validos()
    test_ia_nivel1()
    test_bloqueo()
    test_validar_tablero()
    test_procesar_jugada_multiples_flanqueos()
    test_determinar_ganador()
    test_inicializar_partida()

    print("¡Todos los tests pasaron exitosamente! ")