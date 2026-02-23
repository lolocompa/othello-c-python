#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "othello.h"


void test_leer_encabezado() {
    printf("TEST LEER ENCABEZADO: \n");
    
    // CASO 1: encabezado Válido
    FILE *f = fopen("test_temp_header.txt", "w");
    if (!f) return;
    // Escribimos un formato válido (con espacios para probar flexibilidad)
    fprintf(f, "Juan, B\nMaria,N\nB"); 
    fclose(f);

    Juego partida;
    partida.jugador1.nombre = NULL;
    partida.jugador2.nombre = NULL;

    f = fopen("test_temp_header.txt", "r");
    int resultado = leer_encabezado(f, &partida);
    fclose(f);
    
    int paso_valido = 0;
    if (resultado == 1 && 
        strcmp(partida.jugador1.nombre, "Juan") == 0 && 
        partida.jugador1.color == 'B' &&
        partida.jugador2.color == 'N') {
        paso_valido = 1;
    }
    liberar_juego(&partida); // limpiamos


    // CASO 2: encabezado Inválido (Nombre vacío)
    f = fopen("test_temp_header.txt", "w");
    fprintf(f, ", B\nMaria, N\nB"); // falta nombre jugador 1
    fclose(f);

    f = fopen("test_temp_header.txt", "r");

    partida.jugador1.nombre = NULL;
    partida.jugador2.nombre = NULL;
    
    resultado = leer_encabezado(f, &partida); // Debería fallar
    fclose(f);

    if (paso_valido && resultado == 0) {
        printf("  [PASÓ] Detecta válidos e inválidos correctamente.\n");
    } else {
        printf("  [FALLÓ] Error en la validación del encabezado.\n");
    }
    
    remove("test_temp_header.txt"); // Borramos archivo temporal
}



void test_gestion_memoria() {
    printf("TEST GESTION DE MEMORIA: \n");
    
    Juego partida;
    
    partida.jugador1.nombre = NULL;
    partida.jugador2.nombre = NULL;

    char temp[] = "JugadorTest";

    // probamos asignación usando la dirección del puntero dentro de la struct
    if (asignar_nombre(&(partida.jugador1.nombre), temp) == 1) {
        
        if (strcmp(partida.jugador1.nombre, temp) == 0) {
            // probamos función de liberación
            liberar_juego(&partida); 
            
            if (partida.jugador1.nombre == NULL && partida.jugador2.nombre == NULL) {
                printf("  [PASÓ] Asignación y Liberación correcta.\n");
            } else {
                printf("  [FALLÓ] Los punteros no quedaron en NULL tras liberar_juego.\n");
            }
        } else {
            printf("  [FALLÓ] El contenido copiado no coincide.\n");
            liberar_juego(&partida); 
        }
    } else {
        printf("  [FALLÓ] La asignación retornó 0.\n");
    }
}



void test_inicializar_tablero() {
    char tablero[8][8];
    inicializar_tablero(tablero);
    
    int errores = 0;
    printf("TEST INICIALIZAR TABLERO: \n");

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            // Las 4 posiciones centrales específicas
            if (i == 3 && j == 3) {
                if (tablero[i][j] != 'B') errores++;
            } else if (i == 4 && j == 4) {
                if (tablero[i][j] != 'B') errores++;
            } else if (i == 3 && j == 4) {
                if (tablero[i][j] != 'N') errores++;
            } else if (i == 4 && j == 3) {
                if (tablero[i][j] != 'N') errores++;
            } 
            // El resto de las celdas deben ser 'X'
            else {
                if (tablero[i][j] != 'X') errores++;
            }
        }
    }

    if (errores == 0) {
        printf("  [PASÓ] (64 celdas verificadas)\n");
    } else {
        printf("  [FALLÓ] Se encontraron %d celdas con valor incorrecto.\n", errores);
    }
}



void test_determinar_ganador() {
    printf("TEST DETERMINAR GANADOR:\n");
    
    Juego partida;
    // Configuración base
    partida.jugador1.color = 'B';
    partida.jugador2.color = 'N';
    partida.jugador1.nombre = NULL;
    partida.jugador2.nombre = NULL;
    
    // escenario 1: empate
    // aprovechamos configuracion inicial
    inicializar_tablero(partida.tablero); // Deja 2 Blancas y 2 Negras
    char resultado = determinar_ganador(&partida);
    
    if (resultado == 'E' && partida.jugador1.fichas == 2 && partida.jugador2.fichas == 2) {
        printf("  [PASÓ] Detecta Empate correctamente (2 vs 2).\n");
    } else {
        printf("  [FALLÓ] Error en Empate. Resultado: %c (B:%d N:%d)\n", resultado, partida.jugador1.fichas, partida.jugador2.fichas);
    }

    // escenario 2: ganan negras
    // limpiamos tablero y ponemos escenario: 3 Negras vs 1 Blanca
    for(int i=0; i<8; i++) for(int j=0; j<8; j++) partida.tablero[i][j] = 'X';
    partida.tablero[0][0] = 'N';
    partida.tablero[0][1] = 'N';
    partida.tablero[0][2] = 'N';
    partida.tablero[0][3] = 'B';

    resultado = determinar_ganador(&partida);
    if (resultado == 'N' && partida.jugador2.fichas == 3 && partida.jugador1.fichas == 1) {
        printf("  [PASÓ] Detecta Victoria Negras.\n");
    } else {
        printf("  [FALLÓ] Error en Victoria Negras.\n");
    }

    // escenario 3: ganan blancas
    //  5 Blancas vs 0 Negras 
    for(int i=0; i<8; i++) for(int j=0; j<8; j++) partida.tablero[i][j] = 'X';
    for(int k=0; k<5; k++) partida.tablero[0][k] = 'B';

    resultado = determinar_ganador(&partida);
    if (resultado == 'B' && partida.jugador1.fichas == 5) {
        printf("  [PASÓ] Detecta Victoria Blancas.\n");
    } else {
        printf("  [FALLÓ] Error en Victoria Blancas.\n");
    }
}



void test_contar_y_voltear() {
    char tablero[8][8];
    inicializar_tablero(tablero); 

    // escenario: Fila 0 -> [B] [N] [N] [X] ...
    tablero[0][0] = 'B';
    tablero[0][1] = 'N';
    tablero[0][2] = 'N';

    printf("TEST CONTAR Y VOLTEAR:\n");

    // primer caso: Solo contamos (ejecutar = 0) desde la posición (0,3) hacia la izquierda (0,-1)
    int count = contar_y_voltear(tablero, 0, 3, 0, -1, 'B', 0);
    if (count == 2 && tablero[0][1] == 'N') {
        printf("  Solo contar: [PASÓ]\n");
    } else {
        printf("  Solo contar: [FALLÓ]\n");
    }

    // segundo caso: Contar y Voltear (ejecutar = 1)
    contar_y_voltear(tablero, 0, 3, 0, -1, 'B', 1);
    if (tablero[0][1] == 'B' && tablero[0][2] == 'B') {
        printf("  Voltear fichas: [PASÓ]\n");
    } else {
        printf("  Voltear fichas: [FALLÓ]\n");
    }

    // tercer caso: sin ficha propia al final 
    tablero[0][0] = 'N';
    if (contar_y_voltear(tablero, 0, 3, 0, -1, 'B', 0) == 0) {
        printf("  Sin flanqueo al final: [PASÓ]\n");
    } else {
        printf("  Sin flanqueo al final: [FALLÓ]\n");
    }


    // cuarto caso: probamos contar en direccion diagonal
    inicializar_tablero(tablero);
    tablero[2][2] = 'B'; 
    tablero[3][3] = 'N';
    // Jugamos desde (4,4) mirando hacia arriba-izquierda (-1, -1)
    // Debería capturar 1 ficha
    if (contar_y_voltear(tablero, 4, 4, -1, -1, 'B', 0) == 1) {
        printf("  Conteo Diagonal: [PASÓ]\n");
    } else {
        printf("  Conteo Diagonal: [FALLÓ]\n");
    }
}




void test_procesar_jugada() {
    printf("TEST PROCESAR JUGADA:\n");
    char tablero[8][8];
    inicializar_tablero(tablero); 

    // escenario 1: jugada valida, se produce flanqueo
    // negras juegan D3. Flanquean la B en D4.
    if (procesar_jugada(tablero, "D3", 'N') == 1 && tablero[3][3] == 'N') {
        printf("  [PASÓ] Jugada válida ejecutada.\n");
    } else {
        printf("  [FALLÓ] No procesó una jugada válida.\n");
    }

    // escenario 2: jugada invalida, casilla ocupada
    // intentamos jugar donde ya hay ficha (D3 ahora tiene 'N' del paso anterior)
    if (procesar_jugada(tablero, "D3", 'B') == 0) {
        printf("  [PASÓ] Rechaza casilla ocupada.\n");
    } else {
        printf("  [FALLÓ] Permitió jugar en casilla ocupada.\n");
    }

    // escenario 3: jugada invalida, no se produce flanqueo
    // Intentamos jugar en A1 (0,0). Está vacía, pero no flanquea nada.
    if (procesar_jugada(tablero, "A1", 'N') == 0) {
        printf("  [PASÓ] Rechaza jugada sin flanqueo (aislada).\n");
    } else {
        printf("  [FALLÓ] Permitió jugada sin capturar fichas.\n");
    }

    // escenario 4: jugada invalida, formato incorrecto (rango inadecuado)
    // Intentamos coordenadas imposibles
    if (procesar_jugada(tablero, "Z9", 'N') == 0 && procesar_jugada(tablero, "A9", 'N') == 0) {
        printf("  [PASÓ] Rechaza coordenadas fuera de rango.\n");
    } else {
        printf("  [FALLÓ] No validó el rango del tablero.\n");
    }
}



void test_puede_mover() {
    char tablero[8][8];
    printf("TEST PUEDE MOVER:\n");

    // caso: Tablero inicial (Siempre hay movimientos)
    inicializar_tablero(tablero);
    if (puede_mover(tablero, 'B') == 1) {
        printf("  Estado inicial: [PASÓ]\n");
    } else {
        printf("  Estado inicial: [FALLÓ]\n");
    }

    // caso: Jugador bloqueado
    // llenamos el tablero solo con fichas de un color
    for(int i=0; i<8; i++) {
        for(int j=0; j<8; j++) {
            tablero[i][j] = 'B';
        } 
    } 
    // Dejamos un espacio vacío pero sin posibilidad de flanqueo
    tablero[0][0] = 'X'; 
    
    if (puede_mover(tablero, 'N') == 0) {
        printf("  Jugador bloqueado: [PASÓ]\n");
    } else {
        printf("  Jugador bloqueado: [FALLÓ]\n");
    }
}


void test_carga() {
    printf("TEST CARGA + MOVIMIENTOS): \n");
    
    // Creamos un archivo de partida completo temporal
    FILE *f = fopen("test_full_game.txt", "w");
    if (!f) return;
    
    fprintf(f, "Jugador1,B\n");
    fprintf(f, "Jugador2,N\n");
    fprintf(f, "N\n"); // empiezan Negras
    // Jugadas
    fprintf(f, "D3\n"); // Jugada válida: N mueve a D3 (voltea D4)
    fclose(f);

    Juego partida;
    partida.jugador1.nombre = NULL;
    partida.jugador2.nombre = NULL;
    partida.estado = OK;

    // llamamos a la función 
    cargar_partida("test_full_game.txt", &partida);

    // verificamos:
    // 1. Estado debe ser OK
    // 2. tablero[3][3] (D4) debe ser 'N' 
    // 3. Turno debe haber cambiado a 'B'
    
    if (partida.estado == OK && 
        partida.tablero[3][3] == 'N' && 
        partida.turno_actual == 'B') {
        printf("  [PASÓ] Partida cargada y jugada ejecutada.\n");
    } else {
        printf("  [FALLÓ] Estado: %d, Ficha D4: %c, Turno: %c\n", 
               partida.estado, partida.tablero[3][3], partida.turno_actual);
    }

    liberar_juego(&partida);
    remove("test_full_game.txt");
}






int main() {
    printf("INICIANDO BATERIA DE TESTS...\n");
    test_gestion_memoria();
    test_inicializar_tablero();
    test_contar_y_voltear();
    test_puede_mover();
    test_procesar_jugada();
    test_determinar_ganador();
    test_leer_encabezado();
    test_carga();
    printf("TESTS FINALIZADOS.\n");
    return 0;
}