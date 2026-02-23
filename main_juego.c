#include <stdio.h>
#include "othello.h"

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Uso: %s <archivo_partida> <archivo_salida>\n", argv[0]);
        return 1;
    }

    char *archivo_entrada = argv[1];
    char *archivo_salida = argv[2];

    // inicializamos partida
    Juego partida;
    partida.jugador1.nombre = NULL;
    partida.jugador2.nombre = NULL;
    partida.estado = OK;

    cargar_partida(archivo_entrada, &partida);

    gestionar_resultado(archivo_salida, &partida);
    
    // liberamos la memoria
    int estado_final = partida.estado; 
    liberar_juego(&partida);

    return (estado_final == OK) ? 0 : 1;
}