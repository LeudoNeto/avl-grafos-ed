#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;

    Node(int v) : value(v), left(nullptr), right(nullptr) {}
};

int maxEntre(int a, int b) {
    return (a > b) ? a : b;
}

int altura(Node* node) {
    if (node == nullptr) return -1;
    return 1 + maxEntre(altura(node->left), altura(node->right));
}

int fatorBalanceamento(Node* node) {
    if (node == nullptr) return 0;
    return altura(node->left) - altura(node->right);
}

void printTree(Node* node, string indent = "", bool last = true) {
    if (node != nullptr) {
        cout << indent;
        if (last) {
            cout << "└─";
            indent += "  ";
        } else {
            cout << "├─";
            indent += "| ";
        }
        cout << node->value << '(' << altura(node) << ')' << endl;

        printTree(node->left, indent, false);
        printTree(node->right, indent, true);
    }
}

Node* rotacionaEsquerda(Node* node) {
    Node* direita = node->right;
    Node* sub_esq = direita->left;

    direita->left = node;
    node->right = sub_esq;

    return direita;
}

Node* rotacionaDireita(Node* node) {
    Node* esquerda = node->left;
    Node* sub_dir = esquerda->right;

    esquerda->right = node;
    node->left = sub_dir;

    return esquerda;
}

Node* balanceia(Node* node) {
    int fb = fatorBalanceamento(node);
    int fb_esq = fatorBalanceamento(node->left);
    int fb_dir = fatorBalanceamento(node->right);

    if (fb > 1 && fb_esq >= 0) {
        return rotacionaDireita(node);
    }
    else if (fb < -1 && fb_dir <= 0) {
        return rotacionaEsquerda(node);
    }
    else if (fb > 1 && fb_esq < 0) {
        node->left = rotacionaEsquerda(node->left);
        return rotacionaDireita(node);
    }
    else if (fb < -1 && fb_dir > 0) {
        node->right = rotacionaDireita(node->right);
        return rotacionaEsquerda(node);
    }
    return node;
}

Node* inserir(Node* node, int value) {
    if (node == nullptr) return new Node(value);

    if (value < node->value) {
        node->left = inserir(node->left, value);
    }
    else if (value > node->value) {
        node->right = inserir(node->right, value);
    }
    else {
        return node;
    }

    return balanceia(node);
}

Node* menorNo(Node* node) {
    if (node == nullptr || node->left == nullptr) return node;
    return menorNo(node->left);
}

Node* remover(Node* node, int value) {
    if (node == nullptr) return node;

    if (value < node->value) {
        node->left = remover(node->left, value);
    }
    else if (value > node->value) {
        node->right = remover(node->right, value);
    }
    else {
        if (node->left == nullptr || node->right == nullptr) {
            Node* temp = node->left ? node->left : node->right;
            delete node;
            return temp;
        }
        else {
            Node* temp = menorNo(node->right);
            node->value = temp->value;
            node->right = remover(node->right, temp->value);
        }
    }

    return balanceia(node);
}

bool estaBalanceada(Node* node) {
    if (node == nullptr) return true;

    int fb = fatorBalanceamento(node);
    if (fb > 1 || fb < -1) {
        return false;
    }

    return estaBalanceada(node->left) && estaBalanceada(node->right);
}

void printPreOrder(Node* node) {
    if (node == nullptr) return;
    cout << node->value << ' ';
    printPreOrder(node->left);
    printPreOrder(node->right);
}

void printInOrder(Node* node) {
    if (node == nullptr) return;
    printInOrder(node->left);
    cout << node->value << ' ';
    printInOrder(node->right);
}

void printPostOrder(Node* node) {
    if (node == nullptr) return;
    printPostOrder(node->left);
    printPostOrder(node->right);
    cout << node->value << ' ';
}

bool buscar(Node* node, int value) {
    if (node == nullptr) return false;
    if (value < node->value) return buscar(node->left, value);
    if (value > node->value) return buscar(node->right, value);
    return node;
}

int main() {
    Node* raiz = nullptr;

    // Questão 1: Construa a árvore binária de busca resultante após a inserção dos valores na ordem:
    // 45,20,60,15,25,50,70,65,80. Em seguida, mostre a árvore após a remoção do nó 60.
    int valores[] = {45, 20, 60, 15, 25, 50, 70, 65, 80};
    int n = sizeof(valores) / sizeof(valores[0]);
    for (int i = 0; i < n; ++i) {
        raiz = inserir(raiz, valores[i]);
    }

    cout << "Questão 1\nÁrvore AVL após inserções:" << endl;
    printTree(raiz);

    raiz = remover(raiz, 60);

    cout << "\nÁrvore AVL após remover o nó 60:" << endl;
    printTree(raiz);


    // Questão 2: Considerando a árvore construída com a sequência: 10,4,15,2,6,12,18
    // Mostre o percurso da árvore em: Pré-ordem, Em-ordem, Pós-ordem.
    Node* raiz2 = nullptr;
    int valores2[] = {10, 4, 15, 2, 6, 12, 18};
    int n2 = sizeof(valores2) / sizeof(valores2[0]);
    for (int i = 0; i < n2; ++i) {
        raiz2 = inserir(raiz2, valores2[i]);
    }

    cout << "\nQuestão 2:\nPercurso Pré-ordem: ";
    printPreOrder(raiz2);
    cout << endl;

    cout << "Percurso Em-ordem: ";
    printInOrder(raiz2);
    cout << endl;

    cout << "Percurso Pós-ordem: ";
    printPostOrder(raiz2);
    cout << endl;

    
    // Questão 3: Insira os valores na ordem: 10,20,30,40,50,25
    // Mostre passo a passo as rotações realizadas para manter o balanceamento da árvore AVL
    Node* raiz3 = nullptr;
    int valores3[] = {10, 20, 30, 40, 50, 25};
    int n3 = sizeof(valores3) / sizeof(valores3[0]);
    cout << "\nQuestão 3:\n";
    for (int i = 0; i < n3; ++i) {
        raiz3 = inserir(raiz3, valores3[i]);
        cout << "Após inserir " << valores3[i] << ":\n";
        printTree(raiz3);
        cout << endl;
    }

    // Questão 5: Implemente uma estrutura (ou classe) Node para armazenar nós de uma árvore binária de busca.
    // Cada nó deve  armazenar valor, esquerda e direita. Implemente o método inserir(valor) para montar a árvore.
    Node* raiz5 = nullptr;
    int valores5[] = {7, 3, 9, 1, 5, 8, 10};
    int n5 = sizeof(valores5) / sizeof(valores5[0]);
    for (int i = 0; i < n5; ++i) {
        raiz5 = inserir(raiz5, valores5[i]);
    }

    cout << "\nQuestão 5:\nÁrvore após inserir os valores 7, 3, 9, 1, 5, 8, 10:\n";
    printTree(raiz5);
    cout << endl;

    // Questão 6: Implemente o método buscar(valor) que retorna True se o valor estiver na árvore e False caso contrário.
    cout << "Questão 6:\nTestando buscar na árvore da questão 5:\n";
    int testes[] = {5, 11, 8};
    for (int i = 0; i < 3; ++i) {
        int valor = testes[i];
        cout << "Buscar " << valor << ": ";
        if (buscar(raiz5, valor))
            cout << "Encontrado\n";
        else
            cout << "Não encontrado\n";
    }

    // Questão 7: Implemente os métodos de percurso: pre_ordem(), em_ordem(), pos_ordem().
    Node* raiz7 = nullptr;
    int valores7[] = {13, 7, 21, 3, 9, 15, 25};
    int n7 = sizeof(valores7) / sizeof(valores7[0]);
    for (int i = 0; i < n7; ++i) {
        raiz7 = inserir(raiz7, valores7[i]);
    }

    cout << "\nQuestão 7:\n";
    cout << "Árvore:\n";
    printTree(raiz7);

    cout << "\nPré-ordem: ";
    printPreOrder(raiz7);
    cout << endl;

    cout << "Em-ordem: ";
    printInOrder(raiz7);
    cout << endl;

    cout << "Pós-ordem: ";
    printPostOrder(raiz7);
    cout << endl;

    // Questão 8: Implemente a estrutura de dados para manipular árvore AVL com métodos:
    // (a) inserir(valor), (b) altura(no), (c) fator_balanceamento(no), (d) rotações: rotacao_direita(no), rotacao_esquerda(no),
    // (e)  balanceamento automático após inserção e (f) Verificação de Balanceamento Adicione um método esta_balanceada() que
    // percorra toda a árvore e verifique se o fator de balanceamento de todos os nós está entre -1 e 1
    cout << "\nQuestão 8:\n";
    Node* raiz8 = nullptr;
    int valores8[] = {30, 20, 40, 10, 25, 35, 50, 5, 15};
    int n8 = sizeof(valores8) / sizeof(valores8[0]);
    for (int i = 0; i < n8; ++i) {
        raiz8 = inserir(raiz8, valores8[i]);
    }

    cout << "Árvore AVL construída:\n";
    printTree(raiz8);

    // (b) Testando altura de alguns nós
    cout << "\nAltura da raiz (" << raiz8->value << "): " << altura(raiz8) << endl;
    if (raiz8->left)
        cout << "Altura do filho esquerdo (" << raiz8->left->value << "): " << altura(raiz8->left) << endl;
    if (raiz8->right)
        cout << "Altura do filho direito (" << raiz8->right->value << "): " << altura(raiz8->right) << endl;

    // (c) Testando fator de balanceamento de alguns nós
    cout << "\nFator de balanceamento da raiz (" << raiz8->value << "): " << fatorBalanceamento(raiz8) << endl;
    if (raiz8->left)
        cout << "Fator de balanceamento do filho esquerdo (" << raiz8->left->value << "): " << fatorBalanceamento(raiz8->left) << endl;
    if (raiz8->right)
        cout << "Fator de balanceamento do filho direito (" << raiz8->right->value << "): " << fatorBalanceamento(raiz8->right) << endl;

    // (d) Testando rotações manualmente
    cout << "\nRotação à direita na raiz (desbalanceando):\n";
    Node* desbalanceada = rotacionaDireita(raiz8); // Agora a árvore pode ficar desbalanceada
    printTree(desbalanceada);

    cout << "\nRotação à direita novamente (mais desbalanceamento):\n";
    desbalanceada = rotacionaDireita(desbalanceada);
    printTree(desbalanceada);

    cout << "\nA árvore está balanceada? ";
    if (estaBalanceada(desbalanceada))
        cout << "Sim\n";
    else
        cout << "Não\n";

    // (e) Balanceando novamente usando balanceia
    cout << "\nBalanceando novamente a árvore manualmente:\n";
    Node* balanceada = balanceia(desbalanceada);
    printTree(balanceada);

    // (f) Verificação de balanceamento
    cout << "\nA árvore está balanceada? ";
    if (estaBalanceada(desbalanceada))
        cout << "Sim\n";
    else
        cout << "Não\n";

    return 0;
}
