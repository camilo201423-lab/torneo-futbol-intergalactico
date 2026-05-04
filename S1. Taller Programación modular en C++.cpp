/*
 * ============================================================
 *  TORNEO DE FÚTBOL INTERGALÁCTICO - GadgetXpress
 * ============================================================
 *  Autor  : Estudiante
 *  Fecha  : 2026
 *  Descripción:
 *    Programa de gestión de la tabla de posiciones del torneo
 *    intergaláctico. Permite visualizar, buscar y agregar
 *    equipos con validación de consistencia de datos.
 * ============================================================
 */

#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>
using namespace std;

// ============================================================
//  CONSTANTES
// ============================================================
const int MAX_EQUIPOS    = 20;   // 16 iniciales + hasta 4 nuevos
const int MAX_NUEVOS     = 4;    // máximo de equipos que se pueden agregar

// ============================================================
//  ESTRUCTURA DE DATOS
// ============================================================
struct Equipo {
    string nombre;
    int partidosJugados;
    int partidosGanados;
    int partidosEmpatados;
    int partidosPerdidos;
    int puntos;
};

// ============================================================
//  PROTOTIPOS
// ============================================================
void   reconstruirDatos(Equipo equipos[], int total);
int    calcularEmpatados(const Equipo& e);
int    calcularPerdidos(const Equipo& e);
void   mostrarTabla(Equipo equipos[], int total, bool ascendente);
void   mostrarMayorEmpatados(const Equipo equipos[], int total);
void   buscarEquipo(const Equipo equipos[], int total);
bool   validarEquipo(const Equipo& e);
void   agregarEquipo(Equipo equipos[], int& total, int& nuevosAgregados);
void   imprimirEncabezado();
void   imprimirFila(const Equipo& e, int pos);
void   mostrarMenu();

// ============================================================
//  FUNCIÓN PRINCIPAL
// ============================================================
int main() {

    // --- Datos iniciales (partidosEmpatados y partidosPerdidos en 0) ---
    Equipo equipos[MAX_EQUIPOS] = {
        {"Andromeda FC",          12, 4, 0, 0, 13},
        {"Vulcano Academia",      11, 2, 0, 0, 10},
        {"Orion Confederacion",   11, 4, 0, 0, 14},
        {"Sirio Estrellas",       10, 6, 0, 0, 20},
        {"Caronte Titanes",       11, 1, 0, 0,  6},
        {"Quiron Cometas",        10, 5, 0, 0, 17},
        {"Pegaso Pulsares",       11, 7, 0, 0, 24},
        {"Osos Cosmicos",         11, 5, 0, 0, 18},
        {"Via Lactea Nomadas",    11, 6, 0, 0, 20},
        {"Leonidas FC",           11, 5, 0, 0, 16},
        {"Cangrejo Fortaleza",    11, 4, 0, 0, 16},
        {"Cefeo Cumulo",          11, 3, 0, 0, 14},
        {"Atletico Interestelar", 11, 4, 0, 0, 16},
        {"Deportivo Galactico",   11, 2, 0, 0,  8},
        {"Estrella Estelar",      11, 5, 0, 0, 17},
        {"Inter Galaxia",         10, 2, 0, 0, 10}
    };

    int totalEquipos   = 16;
    int nuevosAgregados = 0;

    // Reconstruir los datos faltantes con la lógica de negocio
    reconstruirDatos(equipos, totalEquipos);

    int opcion;
    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore(); // limpiar buffer

        switch (opcion) {
            case 1:
                mostrarTabla(equipos, totalEquipos, false); // mayor a menor
                break;
            case 2:
                mostrarTabla(equipos, totalEquipos, true);  // menor a mayor
                break;
            case 3:
                mostrarMayorEmpatados(equipos, totalEquipos);
                break;
            case 4:
                buscarEquipo(equipos, totalEquipos);
                break;
            case 5:
                agregarEquipo(equipos, totalEquipos, nuevosAgregados);
                break;
            case 0:
                cout << "\n  Hasta pronto, intergalactico!\n\n";
                break;
            default:
                cout << "\n  [!] Opcion invalida. Intente de nuevo.\n";
        }

    } while (opcion != 0);

    return 0;
}

// ============================================================
//  RECONSTRUCCIÓN DE DATOS
//  Calcula partidosEmpatados y partidosPerdidos a partir de
//  la información disponible (ganados, puntos, jugados).
//  Fórmulas:
//    puntos = 3*G + 1*E  ?  E = puntos - 3*G
//    P = jugados - G - E
// ============================================================
void reconstruirDatos(Equipo equipos[], int total) {
    for (int i = 0; i < total; i++) {
        equipos[i].partidosEmpatados = calcularEmpatados(equipos[i]);
        equipos[i].partidosPerdidos  = calcularPerdidos(equipos[i]);
    }
}

// Calcula los partidos empatados: E = puntos - 3*G
int calcularEmpatados(const Equipo& e) {
    return e.puntos - 3 * e.partidosGanados;
}

// Calcula los partidos perdidos: P = jugados - G - E
int calcularPerdidos(const Equipo& e) {
    int empatados = calcularEmpatados(e);
    return e.partidosJugados - e.partidosGanados - empatados;
}

// ============================================================
//  MENÚ
// ============================================================
void mostrarMenu() {
    cout << "\n";
    cout << "  ==========================================\n";
    cout << "   TORNEO DE FUTBOL INTERGALACTICO\n";
    cout << "  ==========================================\n";
    cout << "   1. Tabla de posiciones (mayor a menor)\n";
    cout << "   2. Tabla de posiciones (menor a mayor)\n";
    cout << "   3. Equipo con mas empates\n";
    cout << "   4. Buscar equipo\n";
    cout << "   5. Agregar nuevo equipo\n";
    cout << "   0. Salir\n";
    cout << "  ------------------------------------------\n";
    cout << "   Seleccione una opcion: ";
}

// ============================================================
//  ENCABEZADO DE LA TABLA
// ============================================================
void imprimirEncabezado() {
    cout << "\n";
    cout << left
         << setw(4)  << "Pos"
         << setw(26) << "Equipo"
         << setw(6)  << "PJ"
         << setw(6)  << "PG"
         << setw(6)  << "PE"
         << setw(6)  << "PP"
         << setw(6)  << "Pts"
         << "\n";
    cout << string(60, '-') << "\n";
}

// ============================================================
//  FILA DE LA TABLA
// ============================================================
void imprimirFila(const Equipo& e, int pos) {
    cout << left
         << setw(4)  << pos
         << setw(26) << e.nombre
         << setw(6)  << e.partidosJugados
         << setw(6)  << e.partidosGanados
         << setw(6)  << e.partidosEmpatados
         << setw(6)  << e.partidosPerdidos
         << setw(6)  << e.puntos
         << "\n";
}

// ============================================================
//  OPCIÓN 1 y 2: MOSTRAR TABLA DE POSICIONES
//  Ordena una copia del arreglo por puntos (sin modificar
//  el arreglo original) y la muestra tabulada.
// ============================================================
void mostrarTabla(Equipo equipos[], int total, bool ascendente) {

    // Copiar arreglo para no alterar el orden original
    Equipo copia[MAX_EQUIPOS];
    for (int i = 0; i < total; i++) copia[i] = equipos[i];

    // Ordenamiento burbuja
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            bool intercambiar = ascendente
                ? copia[j].puntos > copia[j + 1].puntos
                : copia[j].puntos < copia[j + 1].puntos;

            if (intercambiar) {
                Equipo tmp  = copia[j];
                copia[j]    = copia[j + 1];
                copia[j + 1] = tmp;
            }
        }
    }

    // Encabezado
    string titulo = ascendente
        ? "  TABLA DE POSICIONES (menor a mayor)"
        : "  TABLA DE POSICIONES (mayor a menor)";
    cout << "\n" << titulo << "\n";
    imprimirEncabezado();

    // Filas
    for (int i = 0; i < total; i++) {
        imprimirFila(copia[i], i + 1);
    }
    cout << "\n";
}

// ============================================================
//  OPCIÓN 3: EQUIPO CON MÁS EMPATES
// ============================================================
void mostrarMayorEmpatados(const Equipo equipos[], int total) {
    int maxIdx = 0;
    for (int i = 1; i < total; i++) {
        if (equipos[i].partidosEmpatados > equipos[maxIdx].partidosEmpatados) {
            maxIdx = i;
        }
    }

    cout << "\n  ===========================\n";
    cout << "   EQUIPO CON MAS EMPATES\n";
    cout << "  ===========================\n";
    imprimirEncabezado();
    imprimirFila(equipos[maxIdx], 1);
    cout << "\n";
}

// ============================================================
//  OPCIÓN 4: BUSCAR EQUIPO POR NOMBRE
//  Búsqueda insensible a mayúsculas/minúsculas.
// ============================================================
void buscarEquipo(const Equipo equipos[], int total) {
    cout << "\n  Ingrese el nombre del equipo: ";
    string busqueda;
    getline(cin, busqueda);

    // Convertir búsqueda a minúsculas para comparación
    string busqMin = busqueda;
    transform(busqMin.begin(), busqMin.end(), busqMin.begin(), ::tolower);

    bool encontrado = false;
    for (int i = 0; i < total; i++) {
        string nombreMin = equipos[i].nombre;
        transform(nombreMin.begin(), nombreMin.end(), nombreMin.begin(), ::tolower);

        if (nombreMin.find(busqMin) != string::npos) {
            if (!encontrado) {
                cout << "\n  Resultado(s) encontrado(s):\n";
                imprimirEncabezado();
                encontrado = true;
            }
            imprimirFila(equipos[i], i + 1);
        }
    }

    if (!encontrado) {
        cout << "\n  [!] No se encontro ningun equipo con ese nombre.\n";
    }
    cout << "\n";
}

// ============================================================
//  VALIDACIÓN DE DATOS DE UN EQUIPO
//  Reglas de consistencia:
//    1) puntos == 3*G + 1*E
//    2) jugados == G + E + P
//    3) No hay valores negativos
// ============================================================
bool validarEquipo(const Equipo& e) {
    bool valido = true;

    // Verificar valores negativos
    if (e.partidosJugados  < 0 || e.partidosGanados < 0 ||
        e.partidosEmpatados < 0 || e.partidosPerdidos < 0 || e.puntos < 0) {
        cout << "  [ERROR] No se permiten valores negativos.\n";
        valido = false;
    }

    // Verificar consistencia de puntos
    int puntosEsperados = 3 * e.partidosGanados + 1 * e.partidosEmpatados;
    if (e.puntos != puntosEsperados) {
        cout << "  [ERROR] Los puntos no son consistentes.\n";
        cout << "          Esperado: " << puntosEsperados
             << " (3x" << e.partidosGanados << " + 1x" << e.partidosEmpatados
             << "), Recibido: " << e.puntos << "\n";
        valido = false;
    }

    // Verificar consistencia de partidos jugados
    int jugadosEsperados = e.partidosGanados + e.partidosEmpatados + e.partidosPerdidos;
    if (e.partidosJugados != jugadosEsperados) {
        cout << "  [ERROR] Los partidos jugados no son consistentes.\n";
        cout << "          Esperado: " << jugadosEsperados
             << " (G:" << e.partidosGanados
             << " + E:" << e.partidosEmpatados
             << " + P:" << e.partidosPerdidos
             << "), Recibido: " << e.partidosJugados << "\n";
        valido = false;
    }

    return valido;
}

// ============================================================
//  OPCIÓN 5: AGREGAR NUEVO EQUIPO
// ============================================================
void agregarEquipo(Equipo equipos[], int& total, int& nuevosAgregados) {

    if (nuevosAgregados >= MAX_NUEVOS) {
        cout << "\n  [!] Se alcanzo el limite de " << MAX_NUEVOS
             << " equipos nuevos. No se pueden agregar mas.\n";
        return;
    }

    cout << "\n  ===========================\n";
    cout << "   AGREGAR NUEVO EQUIPO\n";
    cout << "  ===========================\n";
    cout << "  Espacios disponibles: " << (MAX_NUEVOS - nuevosAgregados) << "\n\n";

    Equipo nuevo;

    cout << "  Nombre del equipo     : ";
    getline(cin, nuevo.nombre);

    cout << "  Partidos jugados      : ";
    cin  >> nuevo.partidosJugados;

    cout << "  Partidos ganados      : ";
    cin  >> nuevo.partidosGanados;

    cout << "  Partidos empatados    : ";
    cin  >> nuevo.partidosEmpatados;

    cout << "  Partidos perdidos     : ";
    cin  >> nuevo.partidosPerdidos;

    cout << "  Puntos                : ";
    cin  >> nuevo.puntos;
    cin.ignore();

    cout << "\n  Verificando consistencia de datos...\n";

    if (validarEquipo(nuevo)) {
        equipos[total] = nuevo;
        total++;
        nuevosAgregados++;
        cout << "  [OK] Equipo \"" << nuevo.nombre << "\" agregado correctamente.\n";
        cout << "       Total de equipos en el torneo: " << total << "\n";
    } else {
        cout << "\n  [ADVERTENCIA] Los datos no son consistentes.\n";
        cout << "                El equipo NO fue guardado.\n";
    }
    cout << "\n";
}
