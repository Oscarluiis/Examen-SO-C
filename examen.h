/* examen.h
   NO modificar este archivo. */

#ifndef EXAMEN_H
#define EXAMEN_H

#include <vector>
#include <string>
using namespace std;

const int TAMANO_PAGINA = 4096;

/* Determinar si un numero de pagina existe dentro de una tabla de paginas de cierto tamano. */
bool pagina_dentro_de_rango(int numero_pagina, int tamano_tabla_paginas);

/* Calcular el tamano total de un proceso a partir de cuantas paginas usa. */
int calcular_tamano_proceso(int paginas_usadas, int tamano_pagina);

/* Marcar como invalida (-1) la posicion de la tabla de paginas indicada. */
vector<int> marcar_pagina_invalida(vector<int> tabla_paginas, int numero_pagina);

/* Determinar si la TLB ya alcanzo su capacidad maxima de entradas. */
bool tlb_llena(const vector<int>& entradas_tlb, int capacidad_maxima);

/* Optimo (reemplazo optimo de paginas): cuando hay que sacar una pagina,
   se saca la que se va a volver a usar mas tarde en el futuro (o que
   nunca se vuelve a usar). Dado el historial de accesos futuros a partir
   del momento del reemplazo y las paginas actualmente en memoria, devolver
   la pagina que conviene reemplazar segun el algoritmo optimo. */
int pagina_optima_a_reemplazar(const vector<int>& paginas_en_memoria, const vector<int>& accesos_futuros);

/* Primer ajuste (First-fit): de una lista de huecos libres, devolver el
   indice del primer hueco que alcance para el proceso.
   Si ninguno alcanza, devolver -1. */
int primer_ajuste(const vector<int>& huecos_libres, int tamano_proceso);

/* Calcular el desplazamiento maximo valido dentro de una pagina de cierto tamano. */
int desplazamiento_maximo(int tamano_pagina);

/* Calcular en que indice de bloque cae un byte especifico de un archivo. */
int indice_bloque_para_byte(int posicion_byte, int tamano_bloque);

/* Calcular cuantos bytes se desperdician (fragmentacion interna) en el
   ultimo bloque usado por un archivo. */
int espacio_desperdiciado_bloque(int tamano_archivo, int tamano_bloque);

/* Contar cuantos enlaces de una lista siguen siendo validos (true = funciona, false = roto). */
int contar_enlaces_validos(const vector<bool>& enlaces);

#endif
