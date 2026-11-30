#include <bits/stdc++.h>

using namespace std;

#define CIMA     0
#define BAIXO    1
#define ESQUERDA 2
#define DIREITA  3

#define TAMP 500

typedef struct sPilha {
    int itens[TAMP];
    int topo;
} Pilha;

Pilha* inic() {
    Pilha *p = new Pilha;
    p->topo = -1;
    return p;
}

bool vazia(Pilha *ptrP) {
    if (ptrP->topo == -1)
        return true;
    return false;
}

bool cheia(Pilha *ptrP) {
    if (ptrP->topo == TAMP - 1)
        return true;
    return false;
}

void empilhar(Pilha *ptrP, int elem) {
    if (cheia(ptrP)) {
        cout << "ERRO: pilha cheia!\n";
        return;
    } else {
        (ptrP->topo)++;
        ptrP->itens[ptrP->topo] = elem;
    }
}

int desempilhar(Pilha *ptrP) {
    int q;
    if (vazia(ptrP)) {
        cout << "ERRO: pilha vazia.\n";
        return -1;
    } else {
        q = ptrP->itens[ptrP->topo];
        (ptrP->topo)--;
        return q;
    }
}

int retornarTopo(Pilha *ptrP) {
    if (vazia(ptrP)) {
        cout << "ERRO: pilha vazia.\n";
        return -1;
    }
    return ptrP->itens[ptrP->topo];
}

struct Tabuleiro {
    int n;
    vector<int> casas; 
    int linhaVazio;    
    int colunaVazio;
};

int direcaoOposta(int dir) {
    if (dir == CIMA)     
        return BAIXO;
    if (dir == BAIXO)    
        return CIMA;
    if (dir == ESQUERDA) 
        return DIREITA;
    return ESQUERDA;
}

string nomeDirecao(int dir) {
    if (dir == CIMA)     
        return "CIMA";
    if (dir == BAIXO)    
        return "BAIXO";
    if (dir == ESQUERDA) 
        return "ESQUERDA";
    return "DIREITA";
}

Tabuleiro criarTabuleiro(int n) {
    Tabuleiro t;
    t.n = n;
    t.casas.resize(n * n);

    for (int i = 0; i < n * n - 1; i++) {
        t.casas[i] = i + 1;
    }
    t.casas[n * n - 1] = 0; 

    t.linhaVazio = n - 1;
    t.colunaVazio = n - 1;
    return t;
}

bool movimentoValido(const Tabuleiro& t, int dir) {
    if (dir == CIMA)     
        return t.linhaVazio > 0;
    if (dir == BAIXO)    
        return t.linhaVazio < t.n - 1;
    if (dir == ESQUERDA) 
        return t.colunaVazio > 0;
    if (dir == DIREITA)  
        return t.colunaVazio < t.n - 1;
    return false;
}

bool executarMovimento(Tabuleiro& t, int dir) {
    if (!movimentoValido(t, dir)) {
        return false;
    }

    int novaLinha = t.linhaVazio;
    int novaColuna = t.colunaVazio;

    if (dir == CIMA)     
        novaLinha--;
    if (dir == BAIXO)    
        novaLinha++;
    if (dir == ESQUERDA) 
        novaColuna--;
    if (dir == DIREITA)  
        novaColuna++;

    int posVazio = t.linhaVazio * t.n + t.colunaVazio;
    int posVizinho = novaLinha * t.n + novaColuna;

    int aux = t.casas[posVazio];
    t.casas[posVazio] = t.casas[posVizinho];
    t.casas[posVizinho] = aux;

    t.linhaVazio = novaLinha;
    t.colunaVazio = novaColuna;
    return true;
}

bool estaResolvido(const Tabuleiro& t) {
    for (int i = 0; i < t.n * t.n - 1; i++) {
        if (t.casas[i] != i + 1) {
            return false;
        }
    }
    return t.casas[t.n * t.n - 1] == 0;
}

bool validarIntegridade(const Tabuleiro& t) {
    if (t.n < 2) return false;

    int total = t.n * t.n;
    int tam = t.casas.size();
    if (tam != total) return false;

    if (t.linhaVazio < 0 || t.linhaVazio >= t.n ||
        t.colunaVazio < 0 || t.colunaVazio >= t.n) {
        return false;
    }
    if (t.casas[t.linhaVazio * t.n + t.colunaVazio] != 0) {
        return false;
    }

    vector<int> contagem(total, 0);
    for (int i = 0; i < total; i++) {
        int valor = t.casas[i];
        if (valor < 0 || valor >= total) 
            return false;
        contagem[valor]++;
        if (contagem[valor] > 1) 
            return false;
    }

    return true;
}

void imprimirTabuleiro(const Tabuleiro& t) {
    for (int i = 0; i < t.n; i++) {
        for (int j = 0; j < t.n; j++) {
            int valor = t.casas[i * t.n + j];
            if (valor == 0) 
                cout << "_\t";
            else            
                cout << valor << "\t";
        }
        cout << "\n";
    }
    cout << "\n";
}

void embaralharTabuleiro(Tabuleiro& t, int qtdPassos, Pilha *ptrP) {
    int todas[4] = { CIMA, BAIXO, ESQUERDA, DIREITA };

    for (int passo = 0; passo < qtdPassos && !cheia(ptrP); passo++) {
        vector<int> opcoes;

        for (int i = 0; i < 4; i++) {
            int d = todas[i];
            if (movimentoValido(t, d)) {
                if (vazia(ptrP) || d != direcaoOposta(retornarTopo(ptrP))) {
                    opcoes.push_back(d);
                }
            }
        }

        int escolhida = opcoes[rand() % opcoes.size()];
        executarMovimento(t, escolhida);
        empilhar(ptrP, escolhida);
    }

    if (estaResolvido(t) && !cheia(ptrP)) {
        for (int i = 0; i < 4; i++) {
            int d = todas[i];
            if (movimentoValido(t, d) && (vazia(ptrP) || d != direcaoOposta(retornarTopo(ptrP)))) {
                executarMovimento(t, d);
                empilhar(ptrP, d);
                break;
            }
        }
    }
}

void resolverPassoAPasso(Tabuleiro& t, Pilha *ptrP) {
    int passo = 1;

    while (!vazia(ptrP)) {
        int ultimoMovimento = desempilhar(ptrP);
        int voltar = direcaoOposta(ultimoMovimento);

        executarMovimento(t, voltar);
        cout << "Passo " << passo << " (" << nomeDirecao(voltar) << "):\n";
        imprimirTabuleiro(t);
        passo++;
    }
}

int main() {
    srand(time(0));

    int n = 0;
    cout << "Digite o tamanho N do tabuleiro (de 2 a 6): ";
    if (!(cin >> n) || n < 2 || n > 6) {
        cout << "Erro: informe um numero inteiro entre 2 e 6.\n";
        return 1;
    }

    Tabuleiro t = criarTabuleiro(n);
    Pilha *historico = inic();

    int qtdPassos = n * n * 2;
    embaralharTabuleiro(t, qtdPassos, historico);

    cout << "\n=== Tabuleiro " << n << "x" << n << " embaralhado ===\n";
    imprimirTabuleiro(t);
    cout << "Integridade OK (1=sim, 0=nao): " << validarIntegridade(t) << "\n\n";

    cout << "=== Solucao passo a passo ===\n";
    resolverPassoAPasso(t, historico);

    cout << "Tabuleiro resolvido (1=sim, 0=nao): " << estaResolvido(t) << "\n";
    cout << "Integridade final (1=sim, 0=nao): " << validarIntegridade(t) << "\n";

    delete historico;
    return 0;
}