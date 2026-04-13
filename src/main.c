/** @file main.c
 * @brief Programa principal para probar la serialización del módulo alumno.
 */

#include "alumno.h"
#include <stdio.h>

/**
 * @brief Función principal del programa.
 * * Crea una instancia de la estructura del alumno, la serializa en formato JSON
 * y muestra el resultado por pantalla.
 * * @return int Estado de finalización (0 para éxito, 1 para error).
 */
int main(void) {
    // Definimos e inicializamos la estructura con tus datos personales
    struct alumno_s yo = {
        .apellido = "ARAMALLO GUANTAY",      // Apellido
        .nombre = "ELIAN LEANDRO",         // Nombre
        .documento = 41179968    // Número de documento
    };

    // Definimos un buffer (arreglo) para almacenar la cadena JSON resultante
    // 200 bytes son más que suficientes para este formato
    char json_resultado[200];
    int longitud;

    // Llamamos a la función Serializar del módulo alumno
    // Pasamos la dirección de memoria de nuestra estructura (&yo)
    longitud = Serializar(&yo, json_resultado, sizeof(json_resultado));

    // Verificamos si la serialización fue exitosa o si faltó espacio
    if (longitud < 0) {
        printf("Error: No hubo espacio suficiente en el buffer para generar el JSON.\n");
        return 1;
    }

    // Si todo salió bien, imprimimos el resultado
    printf("JSON Generado (%d caracteres):\n", longitud);
    printf("%s\n", json_resultado);

    return 0;
}