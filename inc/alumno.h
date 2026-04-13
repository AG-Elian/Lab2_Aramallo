#ifndef ALUMNO_H
#define ALUMNO_H

/** @file alumno.h
 * @brief Módulo para la gestión de datos de alumnos y su serialización.
 */

#include <stdint.h>

/** * @brief Estructura que contiene la información personal del alumno.
 */
typedef struct alumno_s {
    char apellido[50];    /**< Apellido del alumno */
    char nombre[50];      /**< Nombre del alumno */
    uint32_t documento;   /**< Número de documento (usando uint32_t por portabilidad) */
} const * alumno_t;

/**
 * @brief Convierte los datos de un alumno a una cadena en formato JSON.
 * * Esta función toma la estructura del alumno y genera una representación
 * textual siguiendo el formato: 
 * {"apellido":"VALOR","nombre":"VALOR","documento":"VALOR"}
 * * @param[in] alumno Puntero a la estructura constante con los datos.
 * @param[out] cadena Arreglo de caracteres donde se grabará el JSON.
 * @param[in] espacio Tamaño máximo disponible en el arreglo 'cadena'.
 * @return int Longitud de la cadena generada, o -1 si el espacio es insuficiente.
 */
int Serializar(alumno_t alumno, char cadena[], int espacio);

#endif /* ALUMNO_H */