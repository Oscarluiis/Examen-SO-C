// main.cpp
// NO modificar este archivo.

#include <iostream>
#include <vector>
#include <string>
#include "examen.h"
using namespace std;

struct Funcion {
    string nombre;
    double puntos_totales;
    int pruebas_pasadas = 0;
    int pruebas_totales = 0;
    bool fallo_inesperado = false;
};

vector<Funcion> funciones;
Funcion* funcion_actual = nullptr;

void iniciar_funcion(const string& nombre, double puntos) {
    funciones.push_back({nombre, puntos});
    funcion_actual = &funciones.back();
}

void verificar(bool condicion, const string& descripcion) {
    funcion_actual->pruebas_totales++;
    if (condicion) {
        funcion_actual->pruebas_pasadas++;
        cout << "  [OK] " << descripcion << endl;
    } else {
        cout << "  [FALLO] " << descripcion << endl;
    }
}

template <typename F>
void correr_pruebas_de(const string& nombre, double puntos, F pruebas) {
    iniciar_funcion(nombre, puntos);
    cout << nombre << ":" << endl;
    try {
        pruebas();
    } catch (...) {
        funcion_actual->fallo_inesperado = true;
        cout << "  [ERROR] excepcion o fallo durante la ejecucion" << endl;
    }
    cout << endl;
}

int main() {

    correr_pruebas_de("pagina_dentro_de_rango", 1.5, [] {
        verificar(pagina_dentro_de_rango(0, 10) == true, "pagina 0 existe en tabla de 10");
        verificar(pagina_dentro_de_rango(9, 10) == true, "pagina 9 es la ultima valida en tabla de 10");
        verificar(pagina_dentro_de_rango(10, 10) == false, "pagina 10 ya esta fuera de rango");
        verificar(pagina_dentro_de_rango(-1, 10) == false, "pagina negativa no es valida");
    });

    correr_pruebas_de("calcular_tamano_proceso", 1.0, [] {
        verificar(calcular_tamano_proceso(3, 4096) == 12288, "3 paginas de 4096 -> 12288 bytes");
        verificar(calcular_tamano_proceso(1, 4096) == 4096, "1 pagina -> 4096 bytes");
        verificar(calcular_tamano_proceso(0, 4096) == 0, "0 paginas -> 0 bytes");
        verificar(calcular_tamano_proceso(10, 1024) == 10240, "10 paginas de 1024 -> 10240 bytes");
    });

    correr_pruebas_de("marcar_pagina_invalida", 1.5, [] {
        vector<int> tabla = {5, 2, 7};
        auto r1 = marcar_pagina_invalida(tabla, 1);
        verificar(r1[1] == -1, "la pagina 1 queda marcada como invalida");
        verificar(r1[0] == 5 && r1[2] == 7, "las demas paginas no se alteran");

        auto r2 = marcar_pagina_invalida(tabla, 0);
        verificar(r2[0] == -1, "la pagina 0 queda marcada como invalida");

        auto r3 = marcar_pagina_invalida(tabla, 2);
        verificar(r3[2] == -1, "la pagina 2 queda marcada como invalida");
    });

    correr_pruebas_de("tlb_llena", 1.5, [] {
        verificar(tlb_llena({1, 2, 3, 4}, 4) == true, "4 entradas con capacidad 4 -> llena");
        verificar(tlb_llena({1, 2}, 4) == false, "2 entradas con capacidad 4 -> no llena");
        verificar(tlb_llena({}, 4) == false, "TLB vacia -> no llena");
        verificar(tlb_llena({1, 2, 3}, 3) == true, "3 entradas con capacidad 3 -> llena");
    });

    correr_pruebas_de("pagina_optima_a_reemplazar", 3.5, [] {
        verificar(pagina_optima_a_reemplazar({1, 2, 3}, {2, 3, 2}) == 1,
            "la pagina 1 nunca se vuelve a usar en el futuro -> se reemplaza");

        verificar(pagina_optima_a_reemplazar({1, 2, 3}, {3, 1, 3, 2}) == 2,
            "la pagina 2 es la que mas tarda en volver a pedirse (indice 3) -> se reemplaza");

        verificar(pagina_optima_a_reemplazar({4, 5, 6}, {6, 4, 5}) == 5,
            "la pagina 6 se usa primero, la pagina 5 es la que mas tarda -> se reemplaza la 5");

        verificar(pagina_optima_a_reemplazar({1, 2}, {5, 6, 7}) == 1,
            "ninguna pagina en memoria aparece en el futuro, se reemplaza la primera de la lista (1)");
    });

    correr_pruebas_de("primer_ajuste", 1.5, [] {
        vector<int> huecos = {5, 20, 10, 30};
        verificar(primer_ajuste(huecos, 12) == 1, "el primer hueco que alcanza para 12 es el de 20 (indice 1)");
        verificar(primer_ajuste(huecos, 8) == 1, "el hueco de 5 no alcanza, el primero que si es el de 20 (indice 1)");
        verificar(primer_ajuste(huecos, 30) == 3, "solo el hueco de 30 alcanza exacto (indice 3)");
        verificar(primer_ajuste(huecos, 100) == -1, "ningun hueco alcanza para 100 -> -1");
    });

    correr_pruebas_de("desplazamiento_maximo", 3.0, [] {
        verificar(desplazamiento_maximo(4096) == 4095, "pagina de 4096 -> desplazamiento maximo 4095");
        verificar(desplazamiento_maximo(1024) == 1023, "pagina de 1024 -> desplazamiento maximo 1023");
        verificar(desplazamiento_maximo(256) == 255, "pagina de 256 -> desplazamiento maximo 255");
        verificar(desplazamiento_maximo(1) == 0, "pagina de 1 byte -> desplazamiento maximo 0");
    });

    correr_pruebas_de("indice_bloque_para_byte", 3.0, [] {
        verificar(indice_bloque_para_byte(0, 4096) == 0, "byte 0 cae en el bloque 0");
        verificar(indice_bloque_para_byte(4095, 4096) == 0, "ultimo byte del bloque 0 sigue en el bloque 0");
        verificar(indice_bloque_para_byte(4096, 4096) == 1, "byte 4096 ya cae en el bloque 1");
        verificar(indice_bloque_para_byte(9000, 4096) == 2, "byte 9000 cae en el bloque 2");
    });

    correr_pruebas_de("espacio_desperdiciado_bloque", 1.5, [] {
        verificar(espacio_desperdiciado_bloque(10000, 4096) == 2288, "10000 bytes en bloques de 4096 desperdicia 2288");
        verificar(espacio_desperdiciado_bloque(8192, 4096) == 0, "archivo exacto a 2 bloques, no desperdicia nada");
        verificar(espacio_desperdiciado_bloque(1, 4096) == 4095, "archivo de 1 byte desperdicia casi todo el bloque");
        verificar(espacio_desperdiciado_bloque(4096, 4096) == 0, "archivo exacto a un bloque, no desperdicia nada");
    });

    correr_pruebas_de("contar_enlaces_validos", 2.0, [] {
        verificar(contar_enlaces_validos({true, false, true, true}) == 3, "3 de 4 enlaces funcionan");
        verificar(contar_enlaces_validos({false, false}) == 0, "ningun enlace funciona");
        verificar(contar_enlaces_validos({true, true, true}) == 3, "todos los enlaces funcionan");
        verificar(contar_enlaces_validos({}) == 0, "lista vacia -> 0 enlaces validos");
    });

    double puntos_obtenidos_total = 0;
    double puntos_totales_total = 0;

    cout << "===== Resultado =====" << endl;
    for (auto& f : funciones) {
        bool paso_todas = !f.fallo_inesperado
                           && f.pruebas_totales > 0
                           && f.pruebas_pasadas == f.pruebas_totales;
        double puntos_funcion = paso_todas ? f.puntos_totales : 0;

        puntos_obtenidos_total += puntos_funcion;
        puntos_totales_total += f.puntos_totales;

        cout << f.nombre << ": " << f.pruebas_pasadas << "/" << f.pruebas_totales << " pruebas";
        if (f.fallo_inesperado) {
            cout << " (no implementada o con error, 0 puntos)";
        } else {
            cout << " -> " << puntos_funcion << " de " << f.puntos_totales << " puntos";
        }
        cout << endl;
    }

    cout << endl;
    cout << "Puntaje total: " << puntos_obtenidos_total << " de " << puntos_totales_total << endl;

    return 0;
}
