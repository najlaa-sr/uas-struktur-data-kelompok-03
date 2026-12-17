#include "../src/graph.h"
#include <iostream>

int main()
{
    GraphDistribusi graph;

    std::cout << "=== MEMUAT DATA DARI data/rute_awal.txt ===\n";
    if (!graph.muatDariFile("data/rute_awal.txt"))
    {
        std::cout << "[Error] Gagal memuat data rute awal.\n";
        return 1;
    }

    graph.tampilkanJaringan();

    std::cout << "\n=== UJI RUTE TERPENDEK (ALGORITMA DIJKSTRA) ===\n";
    graph.cariRuteTerpendek("Gudang_Pusat", "Hub_Pelabuhan");
    graph.cariRuteTerpendek("Cabang_Timur", "Hub_Pelabuhan");
    graph.cariRuteTerpendek("Cabang_Utara", "Gudang_Pusat");

    return 0;
}
