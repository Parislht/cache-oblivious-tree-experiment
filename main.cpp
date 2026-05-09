#include "CacheObliviousTree.h"
#include "LinkedBST.h"

#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>
#include <cstdint>

using namespace std;
using namespace chrono;

// Genera una secuencia base de claves para construir los árboles
vector<int> prepareKeySet(int N) {
    vector<int> keys;
    keys.reserve(N);
    for (int i = 0; i < N; i++) {
        keys.push_back(i);
    }
    return keys;
}

// Crea un conjunto de consultas aleatorias usando un generador de alta calidad
vector<int> createRandomQueries(int Q, int range, int seed) {
    vector<int> queries;
    queries.reserve(Q);
    mt19937 engine(seed);
    uniform_int_distribution<int> distribution(0, range);

    for (int i = 0; i < Q; i++) {
        queries.push_back(distribution(engine));
    }
    return queries;
}

// Calcula la diferencia de tiempo en milisegundos
double getDurationMs(steady_clock::time_point start, steady_clock::time_point end) {
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

// Ejecuta la fase de búsqueda para el árbol Cache-Oblivious
double runCacheObliviousTest(const CacheObliviousTree& tree, const vector<int>& queries, int& count) {
    count = 0;
    auto start = steady_clock::now();
    for (int val : queries) {
        if (tree.search(val)) count++;
    }
    auto end = steady_clock::now();
    return getDurationMs(start, end);
}

// Ejecuta la fase de búsqueda para el BST de punteros
double runLinkedBSTTest(const LinkedBST& tree, const vector<int>& queries, int& count) {
    count = 0;
    auto start = steady_clock::now();
    for (int val : queries) {
        if (tree.search(val)) count++;
    }
    auto end = steady_clock::now();
    return getDurationMs(start, end);
}

int main() {
    // Verificación de requisitos del problema
    static_assert(sizeof(int) == 4, "Se requiere que los enteros sean de 32 bits.");

    const int N = 1000000;   // 1M de elementos
    const int Q = 1000000;   // 1M de consultas
    const int T = 5;         // Número de experimentos para el promedio
    const int B = 64;        // Tamaño de bloque objetivo (referencial)

    cout << fixed << setprecision(4);
    cout << "==========================================\n";
    cout << "SISTEMA DE PRUEBAS: ESTRUCTURAS AVANZADAS\n";
    cout << "==========================================\n";
    cout << "Configuración: N=" << N << ", Q=" << Q << ", T=" << T << "\n\n";

    vector<int> baseKeys = prepareKeySet(N);

    double sumBuildCO = 0, sumBuildLBST = 0;
    double sumSearchCO = 0, sumSearchLBST = 0;

    for (int t = 1; t <= T; t++) {
        cout << "Iniciando Experimento #" << t << "...\n";
        vector<int> testQueries = createRandomQueries(Q, 2 * N, 54321 + t);

        // Medir construcción del Cache-Oblivious Tree
        auto s1 = steady_clock::now();
        CacheObliviousTree coTree(baseKeys);
        auto e1 = steady_clock::now();
        double dBuildCO = getDurationMs(s1, e1);

        // Medir construcción del Linked BST
        auto s2 = steady_clock::now();
        LinkedBST linkedTree(baseKeys);
        auto e2 = steady_clock::now();
        double dBuildLBST = getDurationMs(s2, e2);

        int foundCO = 0, foundLBST = 0;
        double dSearchCO = runCacheObliviousTest(coTree, testQueries, foundCO);
        double dSearchLBST = runLinkedBSTTest(linkedTree, testQueries, foundLBST);

        sumBuildCO += dBuildCO; sumBuildLBST += dBuildLBST;
        sumSearchCO += dSearchCO; sumSearchLBST += dSearchLBST;

        cout << "  - Build (CO vs LBST): " << dBuildCO << "ms | " << dBuildLBST << "ms\n";
        cout << "  - Search (CO vs LBST): " << dSearchCO << "ms | " << dSearchLBST << "ms\n";
        if (foundCO != foundLBST) cout << "  [!] Error: Resultados inconsistentes.\n";
        cout << "------------------------------------------\n";
    }

    cout << "\nRESULTADOS PROMEDIO (T=" << T << ")\n";
    cout << "------------------------------------------\n";
    cout << "Cache-Oblivious Tree - Build:  " << sumBuildCO / T << " ms\n";
    cout << "Cache-Oblivious Tree - Search: " << sumSearchCO / T << " ms\n";
    cout << "Linked BST (Pointers) - Build: " << sumBuildLBST / T << " ms\n";
    cout << "Linked BST (Pointers) - Search: " << sumSearchLBST / T << " ms\n";

    return 0;
}