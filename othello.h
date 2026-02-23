#ifndef OTHELLO_H
#define OTHELLO_H

// definición de estados
#define OK 0
#define ERR_ARCHIVO 1
#define ERR_JUGADA 2


typedef struct {
    int df; // dirección fila
    int dc; // dirección columna
} Direccion;

typedef struct {
    char *nombre;
    char color;
    int fichas;
} Jugador;

typedef struct {
    char tablero[8][8];
    Jugador jugador1;
    Jugador jugador2;
    char turno_actual;
    int estado;
    char ultima_jugada[100]; // Para reportar error de jugada
} Juego;

// Prototipos de funciones
void inicializar_tablero(char tablero[][8]);
int asignar_nombre(char **destino, char *fuente);
int contar_y_voltear(char tablero[][8], int fila, int col, int df, int dc, char turno, int ejecutar);
int puede_mover(char tablero[][8], char turno);
int procesar_jugada(char tablero[][8], char *jugada, char turno);
char determinar_ganador(Juego *partida);
void imprimir_tablero(char tablero[][8]);
void cargar_partida(char *archivo, Juego *partida);
void liberar_juego(Juego *partida);
void guardar_tablero_archivo(Juego *partida, char *archivo_salida);
void gestionar_resultado(char *archivo_salida, Juego *partida);
int leer_encabezado(FILE *f, Juego *partida);
void procesar_movimientos(FILE *f, Juego *partida);

#endif