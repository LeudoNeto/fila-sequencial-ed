#include <iostream>
using namespace std;

struct FilaSequencial {
    int* elementos;
    int inicio;
    int fim;
    int tamanhoAtual;
    int tamanhoMax;
};

FilaSequencial criarVazia(int tamanhoMax) {
    FilaSequencial l;
    l.elementos = new int[tamanhoMax];
    l.inicio = 0;
    l.fim = -1;
    l.tamanhoAtual = 0;
    l.tamanhoMax = tamanhoMax;
    return l;
}

bool isFilaVazia(FilaSequencial& l) {
    return l.tamanhoAtual == 0;
}

bool isFilaCheia(FilaSequencial& l) {
    return l.tamanhoAtual == l.tamanhoMax;
}

int obterTamanho(FilaSequencial& l) {
    return l.tamanhoAtual;
}

int obterPrimeiro(FilaSequencial& l) {
    if (l.tamanhoAtual == 0) return -1;

    return l.elementos[l.inicio];
}

bool inserirElemento(FilaSequencial& l, int valor) {
    if (l.tamanhoAtual == l.tamanhoMax) return false;

    l.fim = (l.fim + 1) % l.tamanhoMax;
    l.elementos[l.fim] = valor;
    l.tamanhoAtual++;
    return true;
}

bool retirarElemento(FilaSequencial& l) {
    if (l.tamanhoAtual == 0) return false;

    l.inicio = (l.inicio + 1) % l.tamanhoMax;
    l.tamanhoAtual--;
    return true;
}

void exibirElementos(const FilaSequencial& l) {
    cout << "Elementos da fila: ";
    for (int i = 0; i < l.tamanhoAtual; i++) {
        int idx = (l.inicio + i) % l.tamanhoMax;
        cout << l.elementos[idx] << " ";
    }
    cout << endl;
}


int main() {
    // Criar fila com capacidade para 5 elementos
    FilaSequencial fila = criarVazia(5);

    cout << "Após criação:" << endl;
    exibirElementos(fila);

    // Teste de fila cheia
    cout << "Fila cheia? " << (isFilaCheia(fila) ? "Sim" : "Nao") << endl;
    // Teste de fila vazia
    cout << "Fila vazia? " << (isFilaVazia(fila) ? "Sim" : "Nao") << endl;

    // Teste: inserir elementos
    inserirElemento(fila, 10); // [10]
    cout << "Após inserir 10:" << endl;
    exibirElementos(fila);
    cout << "Primeiro elemento: " << obterPrimeiro(fila) << endl;

    inserirElemento(fila, 20); // [10, 20]
    cout << "Após inserir 20:" << endl;
    exibirElementos(fila);
    cout << "Primeiro elemento: " << obterPrimeiro(fila) << endl;

    inserirElemento(fila, 15); // [10, 20, 15]
    cout << "Após inserir 15:" << endl;
    exibirElementos(fila);
    cout << "Primeiro elemento: " << obterPrimeiro(fila) << endl;

    // Teste: retirar elemento
    retirarElemento(fila); // remove 10, [20, 15]
    cout << "Após retirar elemento (frente):" << endl;
    exibirElementos(fila);
    cout << "Primeiro elemento: " << obterPrimeiro(fila) << endl;

    // Inserir até encher
    inserirElemento(fila, 1);
    inserirElemento(fila, 2);
    inserirElemento(fila, 3);
    cout << "Após inserir até encher:" << endl;
    exibirElementos(fila);
    cout << "Primeiro elemento: " << obterPrimeiro(fila) << endl;

    // Teste de fila cheia
    cout << "Fila cheia? " << (isFilaCheia(fila) ? "Sim" : "Nao") << endl;
    // Teste de fila vazia
    cout << "Fila vazia? " << (isFilaVazia(fila) ? "Sim" : "Nao") << endl;

    // Retirar todos
    while (!isFilaVazia(fila)) {
        retirarElemento(fila);
        exibirElementos(fila);
        cout << "Primeiro elemento: " << obterPrimeiro(fila) << endl;
    }

    // Liberar memória
    delete[] fila.elementos;
    return 0;
}