#ifndef CENSO_H
#define CENSO_H

#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <cstring>

// ============================================================
//  Estructuras de datos
// ============================================================

struct RegistroCenso {
    char departamento[50];
    char municipio[50];
    char grupo_etario[10];
    int  hombres;
    int  mujeres;
    int  total;
};

// Estructura de índice: apunta al offset en el archivo binario
struct Indice {
    char departamento[50];
    char municipio[50];
    char grupo_etario[10];
    long offset;  // posición en archivo binario
};

// Sumatoria por departamento
struct SumaDepartamento {
    std::string departamento;
    long hombres;
    long mujeres;
    long total;
};

// Sumatoria por departamento y municipio
struct SumaMunicipio {
    std::string departamento;
    std::string municipio;
    long hombres;
    long mujeres;
    long total;
};

// Sumatoria por departamento y sexo
struct SumaSexo {
    std::string departamento;
    long hombres;
    long mujeres;
    long total;
};

// ============================================================
//  Declaraciones de funciones
// ============================================================

// 1. Cargar CSV → archivo binario
void cargarCSVaBinario(const std::string& csvPath, const std::string& binPath);

// 2. Crear índice
std::vector<Indice> crearIndice(const std::string& binPath);

// 3. Consulta rápida por índice
void consultarRegistro(const std::string& binPath,
                       const std::vector<Indice>& indice,
                       const std::string& depto,
                       const std::string& muni,
                       const std::string& grupo);

// 4. Merge sort sobre vector de registros (por total descendente)
void mergeSort(std::vector<RegistroCenso>& v, int izq, int der);
void merge(std::vector<RegistroCenso>& v, int izq, int mid, int der);

// 5. Listar todos los registros (del vector ordenado)
void listarRegistros(const std::vector<RegistroCenso>& v);

// 6. Cargar todos los registros del binario a un vector
std::vector<RegistroCenso> cargarTodosLosRegistros(const std::string& binPath);

// 7. Sumatorias y guardado en texto
void generarSumatorias(const std::vector<RegistroCenso>& registros,
                       const std::string& salidaPath);

// Helper
void imprimirLinea(char c = '-', int n = 80);

#endif // CENSO_H
