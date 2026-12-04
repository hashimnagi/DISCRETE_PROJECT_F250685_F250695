#ifndef GRAPHTHEORY_H
#define GRAPHTHEORY_H

#include <iostream>
#include <string>
using namespace std;

const int MAXV = 30;
const int MAXE = MAXV * MAXV;

string upper(const string& s);


struct Graph {
    int n;
    string name[MAXV];
    int adj[MAXV][MAXV];

    Graph();
    int indexOf(const string& s) const;
    void addVertex(const string& s);
    void addEdge(int a, int b);
    void removeEdge(int a, int b);
    bool hasEdge(int a, int b) const;
};

bool sameComponent(const Graph& g, int u, int v);
bool isConnected(const Graph& g);
bool badInput();
void showMatrix(const Graph& g);
Graph testGraph1();
Graph testGraph2();
Graph readCustomGraph();

struct BipartiteResult {
    bool yes;
    int color[MAXV], parent[MAXV], cycle[MAXV + 2], cycleLen;
};

BipartiteResult checkBipartite(const Graph& g);
void showBipartite(const Graph& g);
bool isCycleEdge(const Graph& g, const BipartiteResult& r, int u, int v);
void partA(Graph& g);

bool hamDfs(const Graph& g, int u, int start, bool circuit, int path[], bool used[], int depth);
bool findHamiltonian(const Graph& g, bool circuit, int answer[], int& answerLen);
void printPath(const Graph& g, const int p[], int n);
void explainNoCircuit(const Graph& g);
bool circuitImpossible(const Graph& g, string& msg);
bool hasCandidateEdge(const Graph& g);
void partB(Graph& g);

struct WeightedEdge {
    int u, v, w;
};

void sortEdges(WeightedEdge e[], int n);
int dsuFind(int parent[], int x);
bool dsuUnion(int parent[], int rankv[], int a, int b);
void partC(Graph& g, bool isGraph1, bool isGraph2);

#endif

