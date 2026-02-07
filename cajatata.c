#include <stdio.h>
#include <string.h>
#include <unistd.h>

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
        case Q4:
            return Q4;
        default:
            return Q0;
    }
}

int main() {
    char adn[100];
    int estado = Q0;

    printf("--- DETECTOR DE CAJA TATA (AFD) ---\n");
    printf("Ingrese la secuencia de ADN (A, C, G, T): ");
    scanf("%s", adn);

    printf("\nIniciando procesamiento...\n");
    printf("Estado inicial: Q0\n\n");

    for (int i = 0; i < strlen(adn); i++) {
        char letra = adn[i];
        int estado_anterior = estado;
        
        estado = transicion(estado, letra);

        printf("Leyendo: %c | Transición: Q%d --(%c)--> Q%d\n", 
                letra, estado_anterior, letra, estado);
        
        if (estado == Q4) {
            printf("\n>>> Secuencia TATA detectada en la posición %d <<<\n", i - 3);
            break; 
        }
    }

    if (estado != Q4) {
        printf("\n Secuencia TATA no encontrada en la cadena.\n");
    }

    return 0;
}
