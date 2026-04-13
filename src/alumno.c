#include "alumno.h"
#include <stdio.h>

/**
 * @brief Serializa un campo de tipo texto para JSON.
 * * @param clave Nombre del campo.
 * @param valor Valor del campo (texto).
 * @param cadena Puntero al buffer donde se escribirá.
 * @param espacio Espacio disponible en el buffer.
 * @return int Cantidad de caracteres escritos, o un valor negativo en caso de error.
 */
static int SerializarTexto(const char * clave, const char * valor, char * cadena, int espacio) {
    return snprintf(cadena, espacio, "\"%s\":\"%s\"", clave, valor);
}

/**
 * @brief Serializa un campo de tipo numérico para JSON.
 * * @param clave Nombre del campo.
 * @param valor Valor numérico (entero sin signo de 32 bits).
 * @param cadena Puntero al buffer donde se escribirá.
 * @param espacio Espacio disponible en el buffer.
 * @return int Cantidad de caracteres escritos, o un valor negativo en caso de error.
 */
static int SerializarNumero(const char * clave, uint32_t valor, char * cadena, int espacio) {
    // Nota: En un JSON estándar, los números no llevan comillas.
    return snprintf(cadena, espacio, "\"%s\":%lu", clave, (unsigned long)valor);
}

int Serializar(alumno_t alumno, char cadena[], int espacio) {
    int disponibles = espacio;
    int resultado;
    char * actual = cadena; // Puntero auxiliar para avanzar por el arreglo

    // 1. Abrir la llave del JSON
    resultado = snprintf(actual, disponibles, "{");
    if (resultado < 0 || resultado >= disponibles) return -1;
    disponibles -= resultado;
    actual += resultado;

    // 2. Serializar el Apellido
    resultado = SerializarTexto("apellido", alumno->apellido, actual, disponibles);
    if (resultado < 0 || resultado >= disponibles) return -1;
    disponibles -= resultado;
    actual += resultado;

    // 3. Agregar coma separadora
    resultado = snprintf(actual, disponibles, ",");
    if (resultado < 0 || resultado >= disponibles) return -1;
    disponibles -= resultado;
    actual += resultado;

    // 4. Serializar el Nombre
    resultado = SerializarTexto("nombre", alumno->nombre, actual, disponibles);
    if (resultado < 0 || resultado >= disponibles) return -1;
    disponibles -= resultado;
    actual += resultado;

    // 5. Agregar coma separadora
    resultado = snprintf(actual, disponibles, ",");
    if (resultado < 0 || resultado >= disponibles) return -1;
    disponibles -= resultado;
    actual += resultado;

    // 6. Serializar el Documento
    resultado = SerializarNumero("documento", alumno->documento, actual, disponibles);
    if (resultado < 0 || resultado >= disponibles) return -1;
    disponibles -= resultado;
    actual += resultado;

    // 7. Cerrar la llave del JSON
    resultado = snprintf(actual, disponibles, "}");
    if (resultado < 0 || resultado >= disponibles) return -1;
    disponibles -= resultado;
    actual += resultado;

    // Retornamos la cantidad total de bytes ocupados
    return espacio - disponibles;
}