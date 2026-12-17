#include "graph.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>

GraphDistribusi::GraphDistribusi() : jumlahVertex(0)
{
    for (int i = 0; i < MAX_VERTICES; ++i)
    {
        vertices[i].nama = "";
        vertices[i].headEdge = nullptr;
    }
}

GraphDistribusi::~GraphDistribusi()
{
    bersihkanMemori();
}

void GraphDistribusi::bersihkanMemori()
{
    for (int i = 0; i < jumlahVertex; ++i)
    {
        EdgeNode *current = vertices[i].headEdge;
        while (current != nullptr)
        {
            EdgeNode *temp = current;
            current = current->next;
            delete temp;
        }
        vertices[i].headEdge = nullptr;
        vertices[i].nama = "";
    }
    jumlahVertex = 0;
}

int GraphDistribusi::cariIndexVertex(const std::string &nama) const
{
    for (int i = 0; i < jumlahVertex; ++i)
    {
        if (vertices[i].nama == nama)
        {
            return i;
        }
    }
    return -1;
}

int GraphDistribusi::tambahAtauAmbilIndex(const std::string &nama)
{
    int idx = cariIndexVertex(nama);
    if (idx != -1)
    {
        return idx;
    }
    if (jumlahVertex >= MAX_VERTICES)
    {
        std::cout << "[Peringatan] Kapasitas maksimum simpul (" << MAX_VERTICES << ") tercapai.\n";
        return -1;
    }
    vertices[jumlahVertex].nama = nama;
    vertices[jumlahVertex].headEdge = nullptr;
    ++jumlahVertex;
    return jumlahVertex - 1;
}

void GraphDistribusi::tambahRute(const std::string &asal, const std::string &tujuan, int bobot)
{
    if (asal.empty() || tujuan.empty() || bobot < 0)
    {
        return;
    }

    int idxAsal = tambahAtauAmbilIndex(asal);
    int idxTujuan = tambahAtauAmbilIndex(tujuan);
    if (idxAsal == -1 || idxTujuan == -1)
    {
        return;
    }

    EdgeNode *current = vertices[idxAsal].headEdge;
    while (current != nullptr)
    {
        if (current->tujuanIndex == idxTujuan)
        {
            if (bobot < current->bobot)
            {
                current->bobot = bobot;
            }
            return;
        }
        current = current->next;
    }

    EdgeNode *baru = new EdgeNode(idxTujuan, bobot, vertices[idxAsal].headEdge);
    vertices[idxAsal].headEdge = baru;
}

bool GraphDistribusi::muatDariFile(const std::string &pathFile)
{
    bersihkanMemori();

    std::ifstream file(pathFile);
    if (!file.is_open())
    {
        return false;
    }

    std::string baris;
    while (std::getline(file, baris))
    {
        if (baris.empty() || baris[0] == '#')
        {
            continue;
        }

        std::istringstream iss(baris);
        std::string asal, tujuan;
        int bobot;

        if (iss >> asal >> tujuan >> bobot)
        {
            tambahRute(asal, tujuan, bobot);
        }
    }

    file.close();
    return jumlahVertex > 0;
}

void GraphDistribusi::tampilkanJaringan() const
{
    std::cout << "Daftar Rute Distribusi (" << jumlahVertex << " lokasi):\n";
    for (int i = 0; i < jumlahVertex; ++i)
    {
        std::cout << "  [" << vertices[i].nama << "]";
        EdgeNode *edge = vertices[i].headEdge;
        if (edge == nullptr)
        {
            std::cout << " -> (tidak ada jalur keluar)";
        }
        else
        {
            while (edge != nullptr)
            {
                std::cout << " -> " << vertices[edge->tujuanIndex].nama
                          << " (" << edge->bobot << ")";
                edge = edge->next;
            }
        }
        std::cout << "\n";
    }
}

void GraphDistribusi::cariRuteTerpendek(const std::string &asal, const std::string &tujuan) const
{
    int startIdx = cariIndexVertex(asal);
    int endIdx = cariIndexVertex(tujuan);

    if (startIdx == -1 || endIdx == -1)
    {
        std::cout << "Rute " << asal << " -> " << tujuan
                  << ": Lokasi asal atau tujuan tidak ditemukan.\n";
        return;
    }

    const int INF = std::numeric_limits<int>::max();
    int dist[MAX_VERTICES];
    int prev[MAX_VERTICES];
    bool visited[MAX_VERTICES];

    for (int i = 0; i < jumlahVertex; ++i)
    {
        dist[i] = INF;
        prev[i] = -1;
        visited[i] = false;
    }

    dist[startIdx] = 0;

    for (int count = 0; count < jumlahVertex; ++count)
    {
        int u = -1;
        int minDist = INF;

        for (int i = 0; i < jumlahVertex; ++i)
        {
            if (!visited[i] && dist[i] < minDist)
            {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1 || dist[u] == INF)
        {
            break;
        }

        visited[u] = true;

        EdgeNode *edge = vertices[u].headEdge;
        while (edge != nullptr)
        {
            int v = edge->tujuanIndex;
            if (!visited[v] && dist[u] != INF && dist[u] + edge->bobot < dist[v])
            {
                dist[v] = dist[u] + edge->bobot;
                prev[v] = u;
            }
            edge = edge->next;
        }
    }

    if (dist[endIdx] == INF)
    {
        std::cout << "Rute " << asal << " -> " << tujuan
                  << ": Tidak ada jalur yang menghubungkan.\n";
        return;
    }

    int jalur[MAX_VERTICES];
    int panjangJalur = 0;
    for (int at = endIdx; at != -1; at = prev[at])
    {
        jalur[panjangJalur++] = at;
    }

    std::cout << "Rute terpendek " << asal << " -> " << tujuan << ": ";
    for (int i = panjangJalur - 1; i >= 0; --i)
    {
        std::cout << vertices[jalur[i]].nama;
        if (i > 0)
        {
            std::cout << " -> ";
        }
    }
    std::cout << " (Total bobot: " << dist[endIdx] << ")\n";
}
