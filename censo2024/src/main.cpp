#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "censo.h"

// ============================================================
//  Rutas de archivos (relativas al ejecutable)
// ============================================================
const std::string CSV_PATH  = "../data/censo2024.csv";
const std::string BIN_PATH  = "../data/censo2024.bin";
const std::string SUMA_PATH = "../data/sumatorias.txt";

// ============================================================
//  Menú principal
// ============================================================
void mostrarMenu() {
    std::cout << "\n";
    imprimirLinea('=');
    std::cout << "   SISTEMA DE CONSULTA - CENSO BOLIVIA 2024 (INE)\n";
    imprimirLinea('=');
    std::cout << "  1. Cargar datos CSV al archivo binario\n";
    std::cout << "  2. Crear indice de registros\n";
    std::cout << "  3. Consultar un registro (por departamento/municipio/grupo etario)\n";
    std::cout << "  4. Ordenar archivo por poblacion total (Merge Sort) y listar\n";
    std::cout << "  5. Generar sumatorias y guardar en archivo de texto\n";
    std::cout << "  6. Ejecutar TODO (pasos 1-5 automatico)\n";
    std::cout << "  0. Salir\n";
    imprimirLinea('-');
    std::cout << "  Opcion: ";
}

int main() {
    int opcion;
    std::vector<Indice> indice;
    std::vector<RegistroCenso> registros;
    bool binCargado   = false;
    bool indiceListo  = false;
    bool regCargados  = false;

    std::cout << "\n  Bienvenido al sistema de consulta del Censo Bolivia 2024\n";
    std::cout << "  Datos fuente: INE - Poblacion por municipio y grupo etario\n";

    do {
        mostrarMenu();
        std::cin >> opcion;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (opcion) {
            // --------------------------------------------------
            case 1:
                std::cout << "\n[>] Cargando CSV -> binario...\n";
                cargarCSVaBinario(CSV_PATH, BIN_PATH);
                binCargado = true;
                indiceListo = false;
                regCargados = false;
                break;

            // --------------------------------------------------
            case 2:
                if (!binCargado) {
                    std::cout << "[!] Primero cargue el CSV (opcion 1).\n";
                    break;
                }
                std::cout << "\n[>] Creando indice...\n";
                indice = crearIndice(BIN_PATH);
                indiceListo = true;
                break;

            // --------------------------------------------------
            case 3: {
                if (!indiceListo) {
                    std::cout << "[!] Primero cree el indice (opcion 2).\n";
                    break;
                }
                std::string depto, muni, grupo;
                std::cout << "\n  Departamentos disponibles:\n";
                std::cout << "  Chuquisaca | La Paz | Cochabamba | Oruro | Potosi\n";
                std::cout << "  Tarija | Santa Cruz | Beni | Pando\n\n";
                std::cout << "  Departamento: "; std::getline(std::cin, depto);
                std::cout << "  Municipio   : "; std::getline(std::cin, muni);
                std::cout << "  Grupo etario (ej: 0-4, 5-9, 10-14, ..., 80+): ";
                std::getline(std::cin, grupo);
                consultarRegistro(BIN_PATH, indice, depto, muni, grupo);
                break;
            }

            // --------------------------------------------------
            case 4:
                if (!binCargado) {
                    std::cout << "[!] Primero cargue el CSV (opcion 1).\n";
                    break;
                }
                std::cout << "\n[>] Cargando registros y ordenando con Merge Sort...\n";
                registros = cargarTodosLosRegistros(BIN_PATH);
                mergeSort(registros, 0, (int)registros.size() - 1);
                regCargados = true;
                std::cout << "[OK] Ordenamiento completado. Listando...\n\n";
                listarRegistros(registros);
                break;

            // --------------------------------------------------
            case 5:
                if (!binCargado) {
                    std::cout << "[!] Primero cargue el CSV (opcion 1).\n";
                    break;
                }
                if (!regCargados) {
                    registros = cargarTodosLosRegistros(BIN_PATH);
                }
                std::cout << "\n[>] Generando sumatorias...\n";
                generarSumatorias(registros, SUMA_PATH);
                break;

            // --------------------------------------------------
            case 6:
                std::cout << "\n[>] Ejecutando proceso completo...\n\n";

                // Paso 1: CSV -> Binario
                std::cout << "--- Paso 1: Carga CSV a binario ---\n";
                cargarCSVaBinario(CSV_PATH, BIN_PATH);
                binCargado = true;

                // Paso 2: Indice
                std::cout << "\n--- Paso 2: Creacion de indice ---\n";
                indice = crearIndice(BIN_PATH);
                indiceListo = true;

                // Paso 3: Consulta de ejemplo
                std::cout << "\n--- Paso 3: Consulta de ejemplo (Santa Cruz / Santa Cruz de la Sierra / 20-24) ---\n";
                consultarRegistro(BIN_PATH, indice,
                                  "Santa Cruz", "Santa Cruz de la Sierra", "20-24");

                // Paso 4: Ordenamiento y listado
                std::cout << "\n--- Paso 4: Merge Sort y listado ---\n";
                registros = cargarTodosLosRegistros(BIN_PATH);
                mergeSort(registros, 0, (int)registros.size() - 1);
                regCargados = true;
                listarRegistros(registros);

                // Paso 5: Sumatorias
                std::cout << "\n--- Paso 5: Sumatorias ---\n";
                generarSumatorias(registros, SUMA_PATH);

                std::cout << "\n[OK] Proceso completo finalizado.\n";
                break;

            // --------------------------------------------------
            case 0:
                std::cout << "\n  Hasta luego.\n\n";
                break;

            default:
                std::cout << "[!] Opcion invalida. Intente de nuevo.\n";
        }

    } while (opcion != 0);

    return 0;
}
