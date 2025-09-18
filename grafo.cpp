#include <iostream>
#include <queue>
#include <stack>
#include <vector>

using namespace std;

struct Node {
    char value;
    vector<Node*> adj;

    Node(int v) : value(v) {}
};

struct Grafo {
    vector<Node*> nodes;
};

Node* findInVetor(vector<Node*>& vetor, char value) {
    for (Node* i : vetor) {
        if (i->value == value) return i;
    }
    return nullptr;
}

void printMatrizAdjacencia(Grafo* g) {
    for (Node* a : g->nodes) {
        for (Node* b : g->nodes) {
            if (findInVetor(a->adj, b->value) != nullptr) {
                cout << "1 ";
            }
            else {
                cout << "0 ";
            }
        }
        cout << endl;
    }
    cout << endl;
}

void printBFS(Grafo* g, char value) {
    queue<Node*> q;
    vector<Node*> visitados;

    Node* start = findInVetor(g->nodes, value);
    if (start == nullptr) return;
    cout << value << ' ';
    visitados.push_back(start);

    for (Node* vizinho : start->adj) {
        q.push(vizinho);
    }

    while (!q.empty()) {
        Node* atual = q.front();
        q.pop();

        if (findInVetor(visitados, atual->value) == nullptr) {
            cout << atual->value << ' ';
            visitados.push_back(atual);
            for (Node* vizinho : atual->adj) {
                q.push(vizinho);
            }
        }
    }
    cout << endl;
}

void printDFS(Grafo* g, char value) {
    stack<Node*> s;
    vector<Node*> visitados;

    Node* start = findInVetor(g->nodes, value);
    if (start == nullptr) return;
    cout << value << ' ';
    visitados.push_back(start);

    for (int i = start->adj.size() - 1; i >= 0; i--) {
        s.push(start->adj[i]);
    }

    while (!s.empty()) {
        Node* atual = s.top();
        s.pop();

        if (findInVetor(visitados, atual->value) == nullptr) {
            cout << atual->value << ' ';
            visitados.push_back(atual);
            for (int i = atual->adj.size() - 1; i >= 0; i--) {
                s.push(atual->adj[i]);
            }
        }
    }
    cout << endl;
}

int main() {
    Grafo g;

    Node* A = new Node('A');
    Node* B = new Node('B');
    Node* C = new Node('C');
    Node* D = new Node('D');
    Node* E = new Node('E');
    Node* F = new Node('F');

    g.nodes.push_back(A);
    g.nodes.push_back(B);
    g.nodes.push_back(C);
    g.nodes.push_back(D);
    g.nodes.push_back(E);
    g.nodes.push_back(F);

    A->adj.push_back(B);
    A->adj.push_back(C);

    B->adj.push_back(A);
    B->adj.push_back(D);
    B->adj.push_back(E);

    C->adj.push_back(A);
    C->adj.push_back(F);

    D->adj.push_back(B);

    E->adj.push_back(B);
    E->adj.push_back(F);

    F->adj.push_back(C);
    F->adj.push_back(E);

    cout << "Matriz de Adjacência:\n";
    printMatrizAdjacencia(&g);

    cout << "Busca em Largura (BFS) a partir do nó A:\n";
    printBFS(&g, 'A');

    cout << "\nBusca em Profundidade (DFS) a partir do nó A:\n";
    printDFS(&g, 'A');

    return 0;
}
