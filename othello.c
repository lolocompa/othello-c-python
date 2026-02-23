#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "othello.h"





// asigna memoria para un nombre y lo copia. Devuelve 1 si tuvo éxito, 0 si falló.
int asignar_nombre(char **destino, char *fuente) {
    if (fuente == NULL) return 0;
    *destino = malloc((strlen(fuente) + 1) * sizeof(char));
    if (*destino == NULL) return 0;
    strcpy(*destino, fuente);
    return 1;
}

// libera la memoria y pone punteros en NULL 
void liberar_juego(Juego *partida) {
    if (partida->jugador1.nombre) {
        free(partida->jugador1.nombre);
        partida->jugador1.nombre = NULL;
    }
    if (partida->jugador2.nombre) {
        free(partida->jugador2.nombre);
        partida->jugador2.nombre = NULL;
    }
}


int leer_encabezado(FILE *f, Juego *partida) {
    char temp1[100], temp2[100];
    char c1, c2;
    char turno_temp;

    // lectura de archivo
    if (fscanf(f, "%99[^,], %c\n", temp1, &c1) != 2 ||
        fscanf(f, "%99[^,], %c\n", temp2, &c2) != 2 ||
        fscanf(f, " %c", &turno_temp) != 1) {
        return 0;
    }

    // validaciones de formato
    if ((c1 != 'B' && c1 != 'N') || 
        (c2 != 'N' && c2 != 'B') || 
        (c1 == c2) || 
        (turno_temp != 'B' && turno_temp != 'N')) {
        return 0;
    }


    // validaciones de Strings vacíos 
    if (strlen(temp1) == 0 || strlen(temp2) == 0) {
        return 0;
    }

    // asignamos datos
    partida->jugador1.color = c1;
    partida->jugador2.color = c2;
    partida->turno_actual = turno_temp;

    // Asignamos nombres dinamicamente
    if (!asignar_nombre(&(partida->jugador1.nombre), temp1) || 
        !asignar_nombre(&(partida->jugador2.nombre), temp2)) {
        return 0;
    }

    return 1; // todo salió bien
}



void procesar_movimientos(FILE *f, Juego *partida) {
    char jugada[100];
    
    // limpiamos el salto de linea que dejó el último fscanf del encabezado
    fgets(jugada, sizeof(jugada), f); 

    // Bucle de jugadas
    while (fgets(jugada, sizeof(jugada), f) != NULL && partida->estado == OK) { 
        // obtenemos jugada limpia eliminando el \n
        jugada[strcspn(jugada, "\n")] = 0;

        if (strlen(jugada) == 0) {
            // logica de Pasar Turno
            if (puede_mover(partida->tablero, partida->turno_actual) == 0) {
                partida->turno_actual = (partida->turno_actual == partida->jugador1.color) ? 
                                         partida->jugador2.color : partida->jugador1.color;            
            } else {
                partida->estado = ERR_JUGADA;
                strcpy(partida->ultima_jugada, "PASAR TURNO");
            }
        } else {
            // lógica de jugada normal
            if (strlen(jugada) != 2) {
                partida->estado = ERR_JUGADA;
                strcpy(partida->ultima_jugada, jugada);
            }
            else {
                if (procesar_jugada(partida->tablero, jugada, partida->turno_actual)) {
                    partida->turno_actual = (partida->turno_actual == partida->jugador1.color) ? 
                                             partida->jugador2.color : partida->jugador1.color;
                } else {
                    partida->estado = ERR_JUGADA;
                    strcpy(partida->ultima_jugada, jugada);
                }
            }
        }
    }
}




void cargar_partida(char *archivo, Juego *partida) {
    FILE *f = fopen(archivo, "r");

    if (f == NULL) {
        partida->estado = ERR_ARCHIVO;
        return;
    }
    
    // leemos encabezado
    if (!leer_encabezado(f, partida)) {
        partida->estado = ERR_ARCHIVO;
        fclose(f);
        return;
    }

    //  inicializamos el tablero 
    inicializar_tablero(partida->tablero);

    // simulación del juego
    procesar_movimientos(f, partida);

    fclose(f);
}








void inicializar_tablero(char tablero[][8]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            tablero[i][j] = 'X';
        }
    }
    tablero[3][3] = 'B';
    tablero[4][4] = 'B';
    tablero[3][4] = 'N';
    tablero[4][3] = 'N';
}






int contar_y_voltear(char tablero[][8], int fila, int col, int df, int dc, char turno, int ejecutar) {
    char rival = (turno == 'B') ? 'N' : 'B';
    int f = fila + df;
    int c = col + dc;
    int conteo = 0;

    // avanzar mientras haya fichas del rival y nos mantengamos dentro de los limites
    while (f >= 0 && f < 8 && c >= 0 && c < 8 && tablero[f][c] == rival) {
        f += df;
        c += dc;
        conteo++;
    }

    // verificar si termina el flanqueo con una ficha propia
    if (conteo > 0 && f >= 0 && f < 8 && c >= 0 && c < 8 && tablero[f][c] == turno) {
        if (ejecutar) {
            // en caso de ejecutar volteamos las fichas recorriendo el camino de regreso
            for (int i = 1; i <= conteo; i++) {
                tablero[fila + (i * df)][col + (i * dc)] = turno;
            }
        }
        return conteo;
    }

    return 0;
}





int procesar_jugada(char tablero[][8], char *jugada, char turno) {
    // declaramos una variable local para no modificar el puntero
    // en caso de que haya que pasar de minuscula a mayuscula
    char columna_char = jugada[0];

    // si es minúscula, trabajamos con su versión mayúscula de forma local
    if (columna_char >= 'a' && columna_char <= 'h') {
        columna_char = columna_char - 'a' + 'A';
    }

    int f = jugada[1] - '1';
    int c = columna_char - 'A'; 

    // verificamos limits y casilla libre
    if (f < 0 || f > 7 || c < 0 || c > 7 || tablero[f][c] != 'X') return 0;

    Direccion dirs[8] = {
        {0, 1}, {0, -1}, {1, 0}, {-1, 0}, 
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };    
    int total_volteadas = 0;

    for (int i = 0; i < 8; i++) {
        // Usamos ejecutar = 1 para que cambien las fichas
        total_volteadas += contar_y_voltear(tablero, f, c, dirs[i].df, dirs[i].dc, turno, 1);
    }

    if (total_volteadas > 0) {
        tablero[f][c] = turno;
        return 1;
    }
    return 0;
}









int puede_mover(char tablero[][8], char turno_actual) {
    Direccion dirs[8] = {
        {0, 1}, {0, -1}, {1, 0}, {-1, 0}, 
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };  
    int encontrado = 0; 

    // los bucles se ejecutan solo mientras no hayamos encontrado una jugada
    for (int i = 0; i < 8 && !encontrado; i++) {
        for (int j = 0; j < 8 && !encontrado; j++) {
            
            if (tablero[i][j] == 'X') {
                for (int d = 0; d < 8 && !encontrado; d++) {
                    // usamos ejecutar = 0 porque solo queremos saber si se puede
                    if (contar_y_voltear(tablero, i, j, dirs[d].df, dirs[d].dc, turno_actual, 0) > 0) {
                        encontrado = 1; 
                    }
                }
            }
            
        }
    }

    return encontrado; 
}






void guardar_tablero_archivo(Juego *partida, char *archivo_salida) {
    FILE *f = fopen(archivo_salida, "w");
    if (f == NULL) {
        printf("error al crear o abrir archivo de salida\n");
        return;
    } 

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            fprintf(f, "%c", partida->tablero[i][j]);
        }
        fprintf(f, "\n");
    }
    fprintf(f, "%c\n", partida->turno_actual);
    fclose(f);
}




char determinar_ganador(Juego *partida) {
    // inicializamos contadores
    partida->jugador1.fichas = 0;
    partida->jugador2.fichas = 0;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (partida->tablero[i][j] == partida->jugador1.color) {
                partida->jugador1.fichas++;
            }
            else if (partida->tablero[i][j] == partida->jugador2.color) {
                partida->jugador2.fichas++;
            }
        }
    }

    if (partida->jugador1.fichas > partida->jugador2.fichas) 
        return partida->jugador1.color;
    else if (partida->jugador2.fichas > partida->jugador1.fichas) 
        return partida->jugador2.color;
    else 
        return 'E';
}





void imprimir_tablero(char tablero[][8]) {
    printf("  A B C D E F G H\n");

    for (int i = 0; i < 8; i++) {
        printf("%d", i + 1); 

        for (int j = 0; j < 8; j++) {
            // Si el valor es "X" (vacío), mostramos "_". De lo contrario, mostramos el color (N o B).
            char simbolo = (tablero[i][j] == 'X') ? '_' : tablero[i][j];
            printf(" %c", simbolo);
        }
        
        printf("\n");
    }
}


void gestionar_resultado(char *archivo_salida, Juego *partida) {
    if (partida->estado == ERR_ARCHIVO) {
        printf("Error al abrir o leer el archivo de la partida.\n");
    } 
    else if (partida->estado == ERR_JUGADA) {
        // Determinamos quién cometió el error
        char *culpable = (partida->turno_actual == partida->jugador1.color) ? 
                          partida->jugador1.nombre : partida->jugador2.nombre;
        printf("Jugada invalida de %s, intento jugar %s\n", culpable, partida->ultima_jugada);
        imprimir_tablero(partida->tablero);
    } 
    else if (partida->estado == OK) {
        // logica de partida en curso o terminada
        char color_rival = (partida->turno_actual == partida->jugador1.color) ? 
                            partida->jugador2.color : partida->jugador1.color;

        int puede_actual = puede_mover(partida->tablero, partida->turno_actual);
        int puede_rival = puede_mover(partida->tablero, color_rival);

        // determinamos si el juego sigue
        if (puede_actual || puede_rival) {
            // cambiamos de turno si el actual no tiene movimientos
            if (!puede_actual) {
                partida->turno_actual = color_rival;
            }
            guardar_tablero_archivo(partida, archivo_salida);
            printf("Tablero guardado en: %s", archivo_salida);
        } 
        else {
            // el juego termino
            char resultado = determinar_ganador(partida);
            
            // conteo de fichas
            int f1 = partida->jugador1.fichas;
            int f2 = partida->jugador2.fichas;
            
            // obtenemos el conteo de blancas y negras para mostrarlo
            int fichas_B = (partida->jugador1.color == 'B') ? f1 : f2;
            int fichas_N = (partida->jugador1.color == 'N') ? f1 : f2;

            // imprimimos el recuento
            printf("Recuento Final -> Blancas: %d | Negras: %d\n", fichas_B, fichas_N);
            
            // Mostramos ganador (o empate)
            if (resultado == 'E') {
                printf("Juego terminado, empate!\n");   
            } 
            else if (resultado == partida->jugador1.color) {
                printf("Juego terminado, gano %s!\n", partida->jugador1.nombre);
            } 
            else {
                printf("Juego terminado, gano %s!\n", partida->jugador2.nombre);
            } 
        }
    }
}


