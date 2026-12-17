#ifndef GRAPH_H
#define GRAPH_H

#include <string>

struct EdgeNode
{
    int tujuanIndex;
    int bobot;
    EdgeNode *next;

    EdgeNode(int idx, int w, EdgeNode *nxt = nullptr)
        : tujuanIndex(idx), bobot(w), next(nxt) {}
};

struct VertexNode
{
    std::string nama;
    EdgeNode *headEdge;

    VertexNode() : nama(""), headEdge(nullptr) {}
};

class GraphDistribusi
{
private:
    static const int MAX_VERTICES = 100;
    VertexNode vertices[MAX_VERTICES];
    int jumlahVertex;

    int cariIndexVertex(const std::string &nama) const;
    int tambahAtauAmbilIndex(const std::string &nama);
    void bersihkanMemori();

public:
    GraphDistribusi();
    ~GraphDistribusi();

    bool muatDariFile(const std::string &pathFile);
    void tambahRute(const std::string &asal, const std::string &tujuan, int bobot);
    void tampilkanJaringan() const;
    void cariRuteTerpendek(const std::string &asal, const std::string &tujuan) const;
};

#endif
