/*
* WattControl - Gestor de energia para dueño de un negocio
* Evidencia de Aprendizaje 3
* Asignatura: Programacion Orientada a Objetos - IU Digital de Antioquia
*
* 1. Matriz de precios reales de XM (Anexo B): PRECIOS[7][24] en clase Mercado.
* 2. Funciones propias: promedio(), diaMasCaro(), horaMasCaraSemana(), costoSemana().
* 3. Funciones sobrecargadas: costo(float, float) y costo(const float[7][24]).
* 4. Validacion de cadenas de texto con std::string: empty(), length() y at().
* 5. Simulacion de semana completa (7 dias x 24 h) y Reporte Semanal con ahorro y proyeccion mensual (x4).
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cctype>
#include <stdexcept>

using namespace std;

#define DIAS_SEMANA 7
#define HORAS_DIA 24
#define MAX_CARGAS 5
#define SEMILLA 2026
#define FALLA_CADA 20

// Constantes de negocio (Finca Lechera)
const float POTENCIA_ORDENADORA = 2.2f;
const float POTENCIA_REFRIGERADOR = 3.0f;
const float POTENCIA_BOMBA_RIEGO = 4.5f;
const float POTENCIA_CONTRATADA = 10.0f;
const float PRECIO_BARATO = 600.0f;
const float PRECIO_ESCASEZ = 1500.0f;
const float NIVEL_CRITICO = 40.0f;
const float NIVEL_OBJETIVO = 80.0f;
const int PICO_INICIO = 18;
const int PICO_FIN = 20;

// Nombres de los dias de la semana para reportes
const string NOMBRES_DIAS[DIAS_SEMANA] = {
    "Lunes 21", "Martes 22", "Miercoles 23", "Jueves 24",
    "Viernes 25", "Sabado 26", "Domingo 27"
};

// FUNCIONES PROPIAS Y SOBRECARGADAS (EA3)

// Sobrecarga 1: Calcula el costo de una hora (kW * precio)
float costo(float kW, float precio) {
    return kW * precio;
}

// Sobrecarga 2: Calcula el costo acumulado de toda la matriz semanal [7][24]
float costo(const float costos[7][24]) {
    float total = 0.0f;
    for (int d = 0; d < DIAS_SEMANA; ++d) {
        for (int h = 0; h < HORAS_DIA; ++h) {
            total += costos[d][h];
        }
    }
    return total;
}

// Funcion propia 1: Calcula el promedio de un arreglo unidimensional
float promedio(const float arr[], int n) {
    if (n <= 0) return 0.0f;
    float suma = 0.0f;
    for (int i = 0; i < n; ++i) {
        suma += arr[i];
    }
    return suma / n;
}

// Funcion propia 2: Encuentra el indice del dia mas caro de la semana
int diaMasCaro(const float costosDiarios[DIAS_SEMANA]) {
    int idxMax = 0;
    for (int i = 1; i < DIAS_SEMANA; ++i) {
        if (costosDiarios[i] > costosDiarios[idxMax]) {
            idxMax = i;
        }
    }
    return idxMax;
}

// Funcion propia 3: Identifica el dia, hora y precio mas alto de la matriz semanal
void horaMasCaraSemana(const float precios[7][24], int &diaMax, int &horaMax, float &precioMax) {
    diaMax = 0;
    horaMax = 0;
    precioMax = precios[0][0];
    for (int d = 0; d < DIAS_SEMANA; ++d) {
        for (int h = 0; h < HORAS_DIA; ++h) {
            if (precios[d][h] > precioMax) {
                precioMax = precios[d][h];
                diaMax = d;
                horaMax = h;
            }
        }
    }
}

// Funcion propia 4: Calcula el costo total semanal invocando la sobrecarga
float costoSemana(const float costos[7][24]) {
    return costo(costos);
}

// VALIDACION DE TEXTO CON STRING

string solicitarTextoValidado(const string& mensaje) {
    string entrada;
    bool valido = false;
    do {
        cout << mensaje;
        getline(cin, entrada);


        // Uso obligatorio de metodos de std::string: empty(), length() / size(), at()
        if (entrada.empty()) {
            cout << "  [ERROR] El texto no puede estar vacio. Intente de nuevo.\n";
        } else if (entrada.length() < 3) {
            cout << "  [ERROR] El texto debe tener al menos 3 caracteres.\n";
        } else if (!isupper(static_cast<unsigned char>(entrada.at(0)))) {
            cout << "  [ERROR] La primera letra debe ser mayuscula.\n";
        } else {
            int letras = 0;
            for (size_t i = 0; i < entrada.length(); ++i) {
                if (isalpha(static_cast<unsigned char>(entrada.at(i)))) {
                    ++letras;
                }
            }
            if (letras < 3) {
                cout << "  [ERROR] El texto debe contener al menos 3 letras.\n";
            } else {
                valido = true;
            }
        }
    } while (!valido);
    return entrada;
}

// CLASES DEL SISTEMA WATTCONTROL
