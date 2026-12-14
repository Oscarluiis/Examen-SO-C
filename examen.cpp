/* examen.cpp
   Completar el cuerpo de cada funcion. No cambiar el nombre, los
   parametros ni el tipo de retorno de ninguna funcion. */

#include "examen.h"

/* Ej: tabla de 10 paginas, la pagina 7 si existe, la pagina 15 no. */
bool pagina_dentro_de_rango(int numero_pagina, int tamano_tabla_paginas) {
    return false;
}

/* Ej: un proceso que usa 3 paginas de 4096 bytes cada una ocupa 12288 bytes. */
int calcular_tamano_proceso(int paginas_usadas, int tamano_pagina) {
    return 0;
}

/* Ej: la pagina 4 ya no esta en memoria, se marca su entrada como -1 en la tabla. */
vector<int> marcar_pagina_invalida(vector<int> tabla_paginas, int numero_pagina) {
    return tabla_paginas;
}

/* Ej: si la TLB tiene capacidad para 4 entradas y ya tiene 4 cargadas, esta llena. */
bool tlb_llena(const vector<int>& entradas_tlb, int capacidad_maxima) {
    return false;
}

/* Ej: de las paginas en memoria, se reemplaza la que tarda mas en volver a pedirse (o nunca se vuelve a pedir). */
int pagina_optima_a_reemplazar(const vector<int>& paginas_en_memoria, const vector<int>& accesos_futuros) {
    return -1;
}

/* Ej: de varios huecos libres, se usa el primero que alcance, aunque no sea el mas pequeno. */
int primer_ajuste(const vector<int>& huecos_libres, int tamano_proceso) {
    return -1;
}

/* Ej: con paginas de 4096 bytes, el desplazamiento mas alto posible es 4095. */
int desplazamiento_maximo(int tamano_pagina) {
    return 0;
}

/* Ej: el byte 9000 de un archivo, con bloques de 4096, cae en el bloque 2. */
int indice_bloque_para_byte(int posicion_byte, int tamano_bloque) {
    return 0;
}

/* Ej: archivo de 10000 bytes con bloques de 4096, el ultimo bloque desperdicia 2288 bytes. */
int espacio_desperdiciado_bloque(int tamano_archivo, int tamano_bloque) {
    return 0;
}

/* Ej: de una lista de enlaces donde algunos estan rotos, contar cuantos todavia funcionan. */
int contar_enlaces_validos(const vector<bool>& enlaces) {
    return 0;
}
