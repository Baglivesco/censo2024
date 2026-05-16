#include "censo.h"

// ============================================================
//  Helper
// ============================================================
void imprimirLinea(char c, int n) {
    for (int i = 0; i < n; i++) std::cout << c;
    std::cout << "\n";
}

// ============================================================
//  1. Cargar CSV → archivo binario
// ============================================================
void cargarCSVaBinario(const std::string& csvPath, const std::string& binPath) {
    std::ifstream csv(csvPath);
    if (!csv.is_open()) {
        std::cerr << "[ERROR] No se pudo abrir: " << csvPath << "\n";
        return;
    }

    std::ofstream bin(binPath, std::ios::binary | std::ios::trunc);
    if (!bin.is_open()) {
        std::cerr << "[ERROR] No se pudo crear: " << binPath << "\n";
        return;
    }

    std::string linea;
    std::getline(csv, linea); // saltar encabezado

    int count = 0;
    while (std::getline(csv, linea)) {
        if (linea.empty()) continue;
        std::stringstream ss(linea);
        std::string tok;
        RegistroCenso r{};

        std::getline(ss, tok, ','); strncpy(r.departamento, tok.c_str(), 49);
        std::getline(ss, tok, ','); strncpy(r.municipio,    tok.c_str(), 49);
        std::getline(ss, tok, ','); strncpy(r.grupo_etario, tok.c_str(), 9);
        std::getline(ss, tok, ','); r.hombres = std::stoi(tok);
        std::getline(ss, tok, ','); r.mujeres = std::stoi(tok);
        std::getline(ss, tok, ','); r.total   = std::stoi(tok);

        bin.write(reinterpret_cast<char*>(&r), sizeof(RegistroCenso));
        count++;
    }

    std::cout << "[OK] Archivo binario creado con " << count << " registros.\n";
}

// ============================================================
//  2. Crear índice en memoria
// ============================================================
std::vector<Indice> crearIndice(const std::string& binPath) {
    std::ifstream bin(binPath, std::ios::binary);
    if (!bin.is_open()) {
        std::cerr << "[ERROR] No se pudo abrir binario para indexar.\n";
        return {};
    }

    std::vector<Indice> idx;
    RegistroCenso r{};
    long offset = 0;

    while (bin.read(reinterpret_cast<char*>(&r), sizeof(RegistroCenso))) {
        Indice i{};
        strncpy(i.departamento, r.departamento, 49);
        strncpy(i.municipio,    r.municipio,    49);
        strncpy(i.grupo_etario, r.grupo_etario, 9);
        i.offset = offset;
        idx.push_back(i);
        offset += sizeof(RegistroCenso);
    }

    std::cout << "[OK] Índice creado con " << idx.size() << " entradas.\n";
    return idx;
}

// ============================================================
//  3. Consulta rápida usando el índice
// ============================================================
void consultarRegistro(const std::string& binPath,
                       const std::vector<Indice>& indice,
                       const std::string& depto,
                       const std::string& muni,
                       const std::string& grupo) {
    // Búsqueda lineal sobre el índice (O(n) sobre el índice, no sobre el archivo)
    long found = -1;
    for (const auto& idx : indice) {
        if (std::string(idx.departamento) == depto &&
            std::string(idx.municipio)    == muni  &&
            std::string(idx.grupo_etario) == grupo) {
            found = idx.offset;
            break;
        }
    }

    if (found == -1) {
        std::cout << "[!] Registro no encontrado para: "
                  << depto << " / " << muni << " / " << grupo << "\n";
        return;
    }

    std::ifstream bin(binPath, std::ios::binary);
    bin.seekg(found);
    RegistroCenso r{};
    bin.read(reinterpret_cast<char*>(&r), sizeof(RegistroCenso));

    imprimirLinea('=');
    std::cout << "  REGISTRO ENCONTRADO\n";
    imprimirLinea('=');
    std::cout << std::left
              << std::setw(20) << "Departamento:"  << r.departamento  << "\n"
              << std::setw(20) << "Municipio:"     << r.municipio     << "\n"
              << std::setw(20) << "Grupo etario:"  << r.grupo_etario  << "\n"
              << std::setw(20) << "Hombres:"       << r.hombres       << "\n"
              << std::setw(20) << "Mujeres:"       << r.mujeres       << "\n"
              << std::setw(20) << "Total:"         << r.total         << "\n";
    imprimirLinea('=');
}

// ============================================================
//  4. Merge Sort (por total descendente)
// ============================================================
void merge(std::vector<RegistroCenso>& v, int izq, int mid, int der) {
    std::vector<RegistroCenso> tmp;
    int i = izq, j = mid + 1;
    while (i <= mid && j <= der) {
        if (v[i].total >= v[j].total) tmp.push_back(v[i++]);
        else                           tmp.push_back(v[j++]);
    }
    while (i <= mid) tmp.push_back(v[i++]);
    while (j <= der)  tmp.push_back(v[j++]);
    for (int k = izq; k <= der; k++) v[k] = tmp[k - izq];
}

void mergeSort(std::vector<RegistroCenso>& v, int izq, int der) {
    if (izq >= der) return;
    int mid = (izq + der) / 2;
    mergeSort(v, izq, mid);
    mergeSort(v, mid + 1, der);
    merge(v, izq, mid, der);
}

// ============================================================
//  5. Listar registros ordenados
// ============================================================
void listarRegistros(const std::vector<RegistroCenso>& v) {
    imprimirLinea('=');
    std::cout << std::left
              << std::setw(18) << "Departamento"
              << std::setw(30) << "Municipio"
              << std::setw(12) << "Grupo"
              << std::setw(10) << "Hombres"
              << std::setw(10) << "Mujeres"
              << std::setw(10) << "Total"
              << "\n";
    imprimirLinea('-');
    for (const auto& r : v) {
        std::cout << std::left
                  << std::setw(18) << r.departamento
                  << std::setw(30) << r.municipio
                  << std::setw(12) << r.grupo_etario
                  << std::setw(10) << r.hombres
                  << std::setw(10) << r.mujeres
                  << std::setw(10) << r.total
                  << "\n";
    }
    imprimirLinea('=');
    std::cout << "Total de registros listados: " << v.size() << "\n";
}

// ============================================================
//  6. Cargar todos los registros del binario
// ============================================================
std::vector<RegistroCenso> cargarTodosLosRegistros(const std::string& binPath) {
    std::ifstream bin(binPath, std::ios::binary);
    std::vector<RegistroCenso> v;
    RegistroCenso r{};
    while (bin.read(reinterpret_cast<char*>(&r), sizeof(RegistroCenso))) {
        v.push_back(r);
    }
    return v;
}

// ============================================================
//  7. Generar sumatorias y guardar en texto
// ============================================================
void generarSumatorias(const std::vector<RegistroCenso>& registros,
                       const std::string& salidaPath) {
    // --- a) Por departamento y municipio ---
    std::unordered_map<std::string, SumaMunicipio> mapMuni;
    for (const auto& r : registros) {
        std::string key = std::string(r.departamento) + "|" + std::string(r.municipio);
        auto& s = mapMuni[key];
        s.departamento = r.departamento;
        s.municipio    = r.municipio;
        s.hombres += r.hombres;
        s.mujeres += r.mujeres;
        s.total   += r.total;
    }

    // --- b) Por departamento ---
    std::unordered_map<std::string, SumaDepartamento> mapDepto;
    for (const auto& [k, sm] : mapMuni) {
        auto& sd = mapDepto[sm.departamento];
        sd.departamento = sm.departamento;
        sd.hombres += sm.hombres;
        sd.mujeres += sm.mujeres;
        sd.total   += sm.total;
    }

    // Ordenar por total descendente
    std::vector<SumaDepartamento> vDepto;
    for (const auto& [k, v] : mapDepto) vDepto.push_back(v);
    std::sort(vDepto.begin(), vDepto.end(),
              [](const SumaDepartamento& a, const SumaDepartamento& b){
                  return a.total > b.total;
              });

    std::vector<SumaMunicipio> vMuni;
    for (const auto& [k, v] : mapMuni) vMuni.push_back(v);
    std::sort(vMuni.begin(), vMuni.end(),
              [](const SumaMunicipio& a, const SumaMunicipio& b){
                  return a.total > b.total;
              });

    // --- Imprimir en consola ---
    imprimirLinea('*');
    std::cout << "  SUMATORIAS DE POBLACION - CENSO BOLIVIA 2024\n";
    imprimirLinea('*');

    // Por departamento
    std::cout << "\n>>> Por Departamento (descendente):\n";
    imprimirLinea('-');
    std::cout << std::left
              << std::setw(20) << "Departamento"
              << std::setw(12) << "Hombres"
              << std::setw(12) << "Mujeres"
              << std::setw(12) << "Total"
              << "\n";
    imprimirLinea('-');
    for (const auto& d : vDepto) {
        std::cout << std::left
                  << std::setw(20) << d.departamento
                  << std::setw(12) << d.hombres
                  << std::setw(12) << d.mujeres
                  << std::setw(12) << d.total
                  << "\n";
    }

    // Por municipio
    std::cout << "\n>>> Por Departamento y Municipio (descendente):\n";
    imprimirLinea('-');
    std::cout << std::left
              << std::setw(20) << "Departamento"
              << std::setw(30) << "Municipio"
              << std::setw(12) << "Hombres"
              << std::setw(12) << "Mujeres"
              << std::setw(12) << "Total"
              << "\n";
    imprimirLinea('-');
    for (const auto& m : vMuni) {
        std::cout << std::left
                  << std::setw(20) << m.departamento
                  << std::setw(30) << m.municipio
                  << std::setw(12) << m.hombres
                  << std::setw(12) << m.mujeres
                  << std::setw(12) << m.total
                  << "\n";
    }

    // Por departamento y sexo
    std::cout << "\n>>> Por Departamento y Sexo:\n";
    imprimirLinea('-');
    std::cout << std::left
              << std::setw(20) << "Departamento"
              << std::setw(15) << "Hombres"
              << std::setw(15) << "Mujeres"
              << std::setw(12) << "Total"
              << "\n";
    imprimirLinea('-');
    for (const auto& d : vDepto) {
        std::cout << std::left
                  << std::setw(20) << d.departamento
                  << std::setw(15) << d.hombres
                  << std::setw(15) << d.mujeres
                  << std::setw(12) << d.total
                  << "\n";
    }

    // --- Guardar en archivo de texto ---
    std::ofstream out(salidaPath);
    if (!out.is_open()) {
        std::cerr << "[ERROR] No se pudo crear el archivo de salida: " << salidaPath << "\n";
        return;
    }

    out << "========================================\n";
    out << " SUMATORIAS CENSO BOLIVIA 2024 (INE)\n";
    out << "========================================\n\n";

    out << "--- SUMATORIA POR DEPARTAMENTO ---\n";
    out << std::left
        << std::setw(20) << "Departamento"
        << std::setw(12) << "Hombres"
        << std::setw(12) << "Mujeres"
        << std::setw(12) << "Total"
        << "\n";
    out << std::string(56, '-') << "\n";
    for (const auto& d : vDepto) {
        out << std::left
            << std::setw(20) << d.departamento
            << std::setw(12) << d.hombres
            << std::setw(12) << d.mujeres
            << std::setw(12) << d.total
            << "\n";
    }

    out << "\n--- SUMATORIA POR DEPARTAMENTO Y MUNICIPIO ---\n";
    out << std::left
        << std::setw(20) << "Departamento"
        << std::setw(30) << "Municipio"
        << std::setw(12) << "Hombres"
        << std::setw(12) << "Mujeres"
        << std::setw(12) << "Total"
        << "\n";
    out << std::string(86, '-') << "\n";
    for (const auto& m : vMuni) {
        out << std::left
            << std::setw(20) << m.departamento
            << std::setw(30) << m.municipio
            << std::setw(12) << m.hombres
            << std::setw(12) << m.mujeres
            << std::setw(12) << m.total
            << "\n";
    }

    out << "\n--- SUMATORIA POR DEPARTAMENTO Y SEXO ---\n";
    out << std::left
        << std::setw(20) << "Departamento"
        << std::setw(15) << "Hombres"
        << std::setw(15) << "Mujeres"
        << std::setw(12) << "Total"
        << "\n";
    out << std::string(62, '-') << "\n";
    for (const auto& d : vDepto) {
        out << std::left
            << std::setw(20) << d.departamento
            << std::setw(15) << d.hombres
            << std::setw(15) << d.mujeres
            << std::setw(12) << d.total
            << "\n";
    }

    out.close();
    std::cout << "\n[OK] Sumatorias guardadas en: " << salidaPath << "\n";
}
