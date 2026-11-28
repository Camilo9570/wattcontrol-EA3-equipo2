/*
* WattControl - Gestor de energia para dueno de un negocio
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

class Carga {
protected:
    string nombre;
    float potenciaKW;
    bool encendida;
    int horasUso;

public:
    Carga(string nombreCarga, float potencia)
        : nombre(nombreCarga), potenciaKW(potencia), encendida(false), horasUso(0) {}
    virtual ~Carga() = default;

    virtual bool debeEncender(int hora, float precio, float nivel) = 0;
    virtual bool esCritica() const = 0;
    virtual int getHorasMinimas() const { return 0; }

    void encender() {
        encendida = true;
        ++horasUso;
    }

    void apagar() { encendida = false; }
    void establecerEstado(bool nuevoEstado) { encendida = nuevoEstado; }
    void reiniciarHoras() { horasUso = 0; encendida = false; }

    float costoHora(float precio) const {
        return encendida ? costo(potenciaKW, precio) : 0.0f;
    }

    string getNombre() const { return nombre; }
    float getPotencia() const { return potenciaKW; }
    int getHorasUso() const { return horasUso; }
    bool isEncendida() const { return encendida; }
};

class CargaCritica : public Carga {
public:
    CargaCritica(string nombreCarga, float potencia) : Carga(nombreCarga, potencia) {}


    bool esCritica() const override { return true; }


    bool debeEncender(int hora, float precio, float nivel) override {
        (void)hora;
        (void)precio;
        (void)nivel;
        return true;
    }
};

class CargaAplazable : public Carga {
private:
    int horasMinimas;

public:
    CargaAplazable(string nombreCarga, float potencia, int hMin = 5)
        : Carga(nombreCarga, potencia), horasMinimas(hMin) {}

    bool debeEncender(int hora, float precio, float nivel) override {
        bool horaPico = (hora >= PICO_INICIO && hora <= PICO_FIN);
        return !horaPico && precio < PRECIO_BARATO &&
               nivel >= NIVEL_CRITICO && nivel < NIVEL_OBJETIVO;
    }

    bool esCritica() const override { return false; }
    int getHorasMinimas() const override { return horasMinimas; }
};

class Medidor {
private:
    float kWh;
    float costoAcumulado;

public:
    Medidor() : kWh(0.0f), costoAcumulado(0.0f) {}

    void reiniciar() {
        kWh = 0.0f;
        costoAcumulado = 0.0f;
    }

    void registrar(float potencia, float precio) {
        kWh += potencia;
        costoAcumulado += costo(potencia, precio);
    }

    float getKWh() const { return kWh; }
    float getCosto() const { return costoAcumulado; }
};

class Mercado {
private:
    // Matriz Anexo B: Precios reales XM del 21 al 27 de septiembre de 2026
    float PRECIOS[7][24] = {
        {398,398,461,502,502,511,511,502,511,502,511,565,565,565,596,596,753,753,1093,1093,884,753,596,565},
        {415,415,421,499,499,538,538,510,499,499,538,573,538,573,661,712,1040,712,1611,837,860,712,661,661},
        {463,465,465,465,465,467,465,467,465,465,465,465,465,465,504,648,656,656,1612,1273,940,656,648,580},
        {569,569,569,569,569,569,569,569,569,495,569,569,569,569,712,712,712,712,1601,1601,928,712,712,712},
        {526,526,526,526,526,537,537,642,537,537,537,642,537,970,970,970,970,970,1603,1603,970,970,970,833},
        {584,584,598,603,603,640,640,603,598,598,598,705,705,705,705,705,705,705,1602,751,705,705,640,598},
        {456,570,518,609,609,609,570,456,456,456,456,456,456,456,609,609,641,644,890,890,890,817,644,620}
    };

public:
    Mercado() {}

    float precioHora(int dia, int hora) const {
        if (dia >= 0 && dia < DIAS_SEMANA && hora >= 0 && hora < HORAS_DIA) {
            return PRECIOS[dia][hora];
        }
        throw out_of_range("Dia u hora fuera del rango de la matriz de precios.");
    }

    float precioHora(int hora) const {
        return precioHora(0, hora);
    }

    void copiarPrecios(float destino[7][24]) const {
        for (int d = 0; d < DIAS_SEMANA; ++d) {
            for (int h = 0; h < HORAS_DIA; ++h) {
                destino[d][h] = PRECIOS[d][h];
            }
        }
    }
};

class Negocio {
private:
    string nombre;
    string responsable;
    Medidor medidor;
    Carga* cargas[MAX_CARGAS];
    int cantidadCargas;
    Mercado* mercado;

    // Matrices de costos [7][24]
    float costosConGestor[7][24];
    float costosSinGestor[7][24];
    float costosDiariosConGestor[7];
    float costosDiariosSinGestor[7];
    int diasConHorasMinimas[MAX_CARGAS];

    bool semanaSimulada;


    void aplicarLimitePotencia(bool decisiones[], float& potenciaPretendida) const {
        while (potenciaPretendida > POTENCIA_CONTRATADA) {
            int idxMayor = -1;
            float mayorPotencia = -1.0f;
            for (int i = 0; i < cantidadCargas; ++i) {
                if (decisiones[i] && !cargas[i]->esCritica() &&
                    cargas[i]->getPotencia() > mayorPotencia) {
                    mayorPotencia = cargas[i]->getPotencia();
                    idxMayor = i;
                }
            }
            if (idxMayor == -1) {
                break;
            }
            decisiones[idxMayor] = false;
            potenciaPretendida -= mayorPotencia;
        }
    }

public:
    Negocio(string nombreNegocio, string responsableNegocio, Mercado* mercadoNegocio)
        : nombre(nombreNegocio), responsable(responsableNegocio), cantidadCargas(0),
          mercado(mercadoNegocio), semanaSimulada(false) {


        for (int d = 0; d < 7; ++d) {
            costosDiariosConGestor[d] = 0.0f;
            costosDiariosSinGestor[d] = 0.0f;
            for (int h = 0; h < 24; ++h) {
                costosConGestor[d][h] = 0.0f;
                costosSinGestor[d][h] = 0.0f;
            }
        }
        for (int i = 0; i < MAX_CARGAS; ++i) {
            diasConHorasMinimas[i] = 0;
        }
    }

    
    void agregarCarga(Carga* carga) {
        if (cantidadCargas < MAX_CARGAS) {
            cargas[cantidadCargas++] = carga;
        }
    }


    void mostrar() const {


        cout << "  Negocio: " << nombre << "\n";
        cout << "  Responsable: " << responsable << "\n";
        cout << "  Cargas instaladas:\n";
        for (int i = 0; i < cantidadCargas; ++i) {
            cout << "   - " << cargas[i]->getNombre() << " ("
                 << cargas[i]->getPotencia() << " kW)\n";
        }

    }

    
    void evaluar(int hora, float precio, float nivel) {
        cout << "\nLectura manual -> hora " << hora << ", precio " << precio
             << " COP/kWh, embalse " << nivel << " %\n";
        bool decisiones[MAX_CARGAS] = {};
        float potenciaPretendida = 0.0f;
        for (int i = 0; i < cantidadCargas; ++i) {
            decisiones[i] = cargas[i]->debeEncender(hora, precio, nivel);
            if (decisiones[i]) {
                potenciaPretendida += cargas[i]->getPotencia();
            }
        }
        if (potenciaPretendida > POTENCIA_CONTRATADA) {
            cout << "  [ALERTA POTENCIA] Pretendida (" << potenciaPretendida
                 << " kW) supera la contratada (" << POTENCIA_CONTRATADA << " kW).\n";
            aplicarLimitePotencia(decisiones, potenciaPretendida);
        }
        for (int i = 0; i < cantidadCargas; ++i) {
            cout << "  " << setw(26) << left << cargas[i]->getNombre() << right
                 << (decisiones[i] ? "ENCENDER" : "APLAZAR/APAGAR") << "\n";
            cargas[i]->establecerEstado(decisiones[i]);
        }
    }
    

    void simularSemanaReal(float nivelEmbalse = 50.0f) {
        semanaSimulada = false;
        medidor.reiniciar();
        for (int i = 0; i < cantidadCargas; ++i) {
            cargas[i]->reiniciarHoras();
        }
        for (int i = 0; i < MAX_CARGAS; ++i) {
            diasConHorasMinimas[i] = 0;
        }


        float potenciaTotalInstalada = 0.0f;
        for (int i = 0; i < cantidadCargas; ++i) {
            potenciaTotalInstalada += cargas[i]->getPotencia();
        }


        for (int d = 0; d < DIAS_SEMANA; ++d) {
            costosDiariosConGestor[d] = 0.0f;
            costosDiariosSinGestor[d] = 0.0f;
            int horasUsoDia[MAX_CARGAS] = {};


            for (int h = 0; h < HORAS_DIA; ++h) {
                float precio = mercado->precioHora(d, h);


                float costoHoraSinGestor = costo(potenciaTotalInstalada, precio);
                costosSinGestor[d][h] = costoHoraSinGestor;
                costosDiariosSinGestor[d] += costoHoraSinGestor;


                bool decisiones[MAX_CARGAS] = {};
                float potenciaPretendida = 0.0f;
                bool emergencia = precio > PRECIO_ESCASEZ && nivelEmbalse < NIVEL_CRITICO;
                bool fallaLectura = !emergencia && rand() % FALLA_CADA == 0;


                for (int i = 0; i < cantidadCargas; ++i) {
                    if (emergencia || fallaLectura) {
                        decisiones[i] = cargas[i]->esCritica();
                    } else {
                        decisiones[i] = cargas[i]->debeEncender(h, precio, nivelEmbalse);
                    }
                    if (decisiones[i]) {
                        potenciaPretendida += cargas[i]->getPotencia();
                    }
                }


                if (potenciaPretendida > POTENCIA_CONTRATADA) {
                    aplicarLimitePotencia(decisiones, potenciaPretendida);
                }


                float costoHoraConGestor = 0.0f;
                float potenciaHoraConGestor = 0.0f;
                for (int i = 0; i < cantidadCargas; ++i) {
                    if (decisiones[i]) {
                        cargas[i]->encender();
                        ++horasUsoDia[i];
                        potenciaHoraConGestor += cargas[i]->getPotencia();
                        costoHoraConGestor += cargas[i]->costoHora(precio);
                    } else {
                        cargas[i]->apagar();
                    }
                }
                medidor.registrar(potenciaHoraConGestor, precio);
                costosConGestor[d][h] = costoHoraConGestor;
                costosDiariosConGestor[d] += costoHoraConGestor;
            }
            for (int i = 0; i < cantidadCargas; ++i) {
                if (!cargas[i]->esCritica() &&
                    horasUsoDia[i] >= cargas[i]->getHorasMinimas()) {
                    ++diasConHorasMinimas[i];
                }
            }
        }


        semanaSimulada = true;
        cout << "\n[OK] Simulacion de la semana real completada exitosamente.\n";
    }


    void presentarReporteSemanal() const {
        if (!semanaSimulada) {
            cout << "\n[!] Debe ejecutar primero la simulacion de la semana (Opcion 3).\n";
            return;
        }


        float totalConGestor = costoSemana(costosConGestor);
        float totalSinGestor = costoSemana(costosSinGestor);
        float ahorroSemanal = totalSinGestor - totalConGestor;
        float porcentajeAhorro = (totalSinGestor > 0) ? (ahorroSemanal / totalSinGestor * 100.0f) : 0.0f;
        float proyeccionMensual = ahorroSemanal * 4.0f;


        int dMasCaro = diaMasCaro(costosDiariosConGestor);


        float preciosMatriz[7][24];
        mercado->copiarPrecios(preciosMatriz);
        int dMaxPrecio, hMaxPrecio;
        float maxPrecioVal;
        horaMasCaraSemana(preciosMatriz, dMaxPrecio, hMaxPrecio, maxPrecioVal);


        cout << "                 REPORTE SEMANAL DE ENERGIA - WATTCONTROL            \n";
        cout << "  Negocio: " << nombre << "\n";
        cout << "  Responsable: " << responsable << "\n";


        cout << setw(15) << left << "Dia"
             << setw(18) << right << "Sin Gestor (COP)"
             << setw(18) << right << "Con Gestor (COP)"
             << setw(15) << right << "Ahorro (COP)" << "\n";


        for (int d = 0; d < DIAS_SEMANA; ++d) {
            float ahorroDia = costosDiariosSinGestor[d] - costosDiariosConGestor[d];
            cout << setw(15) << left << NOMBRES_DIAS[d]
                 << setw(18) << right << fixed << setprecision(0) << costosDiariosSinGestor[d]
                 << setw(18) << right << fixed << setprecision(0) << costosDiariosConGestor[d]
                 << setw(15) << right << fixed << setprecision(0) << ahorroDia << "\n";
        }


        cout << setw(15) << left << "TOTAL SEMANA"
             << setw(18) << right << fixed << setprecision(0) << totalSinGestor
             << setw(18) << right << fixed << setprecision(0) << totalConGestor
             << setw(15) << right << fixed << setprecision(0) << ahorroSemanal << "\n";


        cout << "\n HALLAZGOS Y METRICAS CLAVE \n";
        cout << "  * Dia mas caro de la semana: " << NOMBRES_DIAS[dMasCaro]
             << " con gestor (" << fixed << setprecision(0)
             << costosDiariosConGestor[dMasCaro] << " COP; sin gestor: "
             << costosDiariosSinGestor[dMasCaro] << " COP)\n";
        cout << "  * Hora con precio de bolsa mas alto: " << NOMBRES_DIAS[dMaxPrecio]
             << " a las " << hMaxPrecio << ":00 h (" << maxPrecioVal << " COP/kWh)\n";
        cout << "  * Ahorro Semanal Logrado: $" << fixed << setprecision(0) << ahorroSemanal
             << " COP (" << setprecision(1) << porcentajeAhorro << "% de ahorro)\n";
        cout << "  * Proyeccion de Ahorro Mensual (x4): $" << fixed << setprecision(0) << proyeccionMensual << " COP\n";
        cout << "  * Consumo registrado en medidor: " << setprecision(2) << medidor.getKWh() << " kWh\n";


        cout << "\n USO DE CARGAS DURANTE LA SEMANA \n";
        for (int i = 0; i < cantidadCargas; ++i) {
            cout << "  * " << setw(26) << left << cargas[i]->getNombre()
                 << " -> " << cargas[i]->getHorasUso() << " horas operadas en la semana\n";
            if (!cargas[i]->esCritica()) {
                cout << "      Dias que cumplieron el minimo de "
                     << cargas[i]->getHorasMinimas() << " h: "
                     << diasConHorasMinimas[i] << "/" << DIAS_SEMANA << "\n";
                if (diasConHorasMinimas[i] < DIAS_SEMANA) {
                    cout << "      [ALERTA] No se cumplio el minimo en todos los dias.\n";
                }
            }
        }
    }
};



int leerEntero(const string& mensaje, int minimo, int maximo) {
    int valor;
    do {
        cout << mensaje;
        cin >> valor;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            valor = minimo - 1;
        }
        if (valor < minimo || valor > maximo) {
            cout << "  [ERROR] Rango permitido: " << minimo << " a " << maximo << ".\n";
        }
    } while (valor < minimo || valor > maximo);
    return valor;
}


float leerPrecio() {
    float precio;
    do {
        cout << "Precio de energia (COP/kWh, mayor a 0): ";
        cin >> precio;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            precio = 0.0f;
        }
        if (precio <= 0.0f) cout << "  [ERROR] El precio debe ser mayor que 0.\n";
    } while (precio <= 0.0f);
    return precio;
}


int main() {
    srand(SEMILLA);


    cout << "        WATTCONTROL     \n";


    string nombreNegocio = solicitarTextoValidado("Ingrese el Nombre del Negocio: ");
    string nombreResponsable = solicitarTextoValidado("Ingrese el Nombre del Responsable: ");


    Mercado mercado;


    CargaCritica ordenadora("Ordenadora electrica", POTENCIA_ORDENADORA);
    CargaCritica refrigerador("Refrigerador de leche", POTENCIA_REFRIGERADOR);
    CargaAplazable riego("Bomba de riego", POTENCIA_BOMBA_RIEGO, 5);


    Negocio negocio(nombreNegocio, nombreResponsable, &mercado);
    negocio.agregarCarga(&ordenadora);
    negocio.agregarCarga(&refrigerador);
    negocio.agregarCarga(&riego);


    negocio.mostrar();


    int opcion;
    int hora = 6;
    float precio = 500.0f;
    float nivel = 50.0f;


    do {
        cout << "\n MENU PRINCIPAL WATTCONTROL \n"
             << "1. Ingresar lectura manual (hora, precio, embalse)\n"
             << "2. Evaluar decision de cargas (lectura manual)\n"
             << "3. Simular la semana real completa (7 dias x 24 h - Anexo B)\n"
             << "4. Ver reporte semanal de ahorro y proyeccion\n"
             << "0. Salir\n";
        opcion = leerEntero("Seleccione una opcion: ", 0, 4);


        switch (opcion) {
            case 1:
                hora = leerEntero("Hora (0 a 23): ", 0, 23);
                precio = leerPrecio();
                nivel = static_cast<float>(leerEntero("Nivel embalse (0 a 100 %): ", 0, 100));
                cout << "  [OK] Lectura manual guardada exitosamente.\n";
                break;
            case 2:
                negocio.evaluar(hora, precio, nivel);
                break;
            case 3:
                negocio.simularSemanaReal(nivel);
                break;
            case 4:
                negocio.presentarReporteSemanal();
                break;
            case 0:
                cout << "\nGracias por utilizar WattControl. Hasta luego.\n";
                break;
            default:
                cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);


    return 0;
}
