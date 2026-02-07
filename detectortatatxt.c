#include <stdio.h>
#include <stdlib.h>

enum { Q0, Q1, Q2, Q3, Q4 };

int transicion(int estado_actual, char letra) {
    switch (estado_actual) {
        case Q0:
            if (letra == 'T') return Q1;
            return Q0;
        case Q1:
            if (letra == 'A') return Q2;
            if (letra == 'T') return Q1; 
            return Q0;
        case Q2:
            if (letra == 'T') return Q3;
            return Q0;
        case Q3:
            if (letra == 'A') return Q4;
            if (letra == 'T') return Q1; 
            return Q0;
        default:
            return Q0;
    }
}

int main() {
    FILE *archivo;
    char letra;
    int estado = Q0;
    int posicion = 0;
    int total_encontrados = 0;

    archivo = fopen("secuencia.txt", "r");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir 'secuencia.txt'.\n");
        return 1;
    }

    printf("--- ANALIZANDO SECUENCIA ---\n\n");

    while ((letra = fgetc(archivo)) != EOF) {
        // Ignorar caracteres basura
        if (letra == '\n' || letra == '\r' || letra == ' ' || letra == '\t') continue;

        posicion++; // Contador de posicion
        int estado_anterior = estado;
        
        estado = transicion(estado, letra);

        printf("Pos:[%03d] | Leyendo: %c | Transición: Q%d --(%c)--> Q%d\n", 
                posicion, letra, estado_anterior, letra, estado);
        
        if (estado == Q4) {
            total_encontrados++;
            printf("\n>>> Secuencia %d TATA detectada (Termina en posición %d) <<<\n\n", 
                    total_encontrados, posicion);
            estado = Q0; 
        }
    }

    printf("\n--- ANÁLISIS FINALIZADO ---\n");
    printf("Total detectados: %d\n", total_encontrados);

    fclose(archivo);
    return 0;
}
