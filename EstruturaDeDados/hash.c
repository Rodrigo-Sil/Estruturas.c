#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_CHAVE 2000000000LL
#define NUM_DIGITOS 10

long long hashDivisao(long long chave, int n);
int hashDobra(long long chave, int n, long long base);
int hashMultQuadrado(long long chave, int n, int k, long long base);
void escolherPosicoes(long long chaves[], int n, int k, int tipo, int pos[]);
int analiseDigitos(long long x, int pos[], int k, int n);


int main() {
    srand(time(NULL));
    int qtdN = 15;
    int tamanhosN[] = {
        65536, 98299, 131072, 196613, 262144, 393209,
        524288, 786431, 1048576, 1572869, 2097152, 3145721,
        4194304, 6291449, 8388608
    };

    FILE *f = fopen("hash.txt", "w");
    if (f) {
        fprintf(f, "n;Divisao;Dobra;Multiplicacao;DigitosQuadratico;DigitosAbsoluto\n");
    }

    printf("--- Testes de Colisoes em Tabelas Hash ---\n");
    printf("%-9s | %-10s | %-10s | %-10s | %-12s | %-12s\n",
           "n", "Divisao", "Dobra", "Multiplicacao", "Dig(Quad)", "Dig(Abs)");

    for (int i = 0; i < qtdN; i++) {
        int n = tamanhosN[i];
        long long colisoes[5] = {0};
        long long *chaves = (long long *)malloc(n * sizeof(long long));
        char *tabela = (char *)malloc(n * sizeof(char));

        if (chaves == NULL || tabela == NULL) {
            printf("Erro de memoria para n = %d\n", n);
            if (chaves) free(chaves);
            if (tabela) free(tabela);
            return 1;
        }

        // Gera as n chaves aleatorias
        for (int j = 0; j < n; j++) chaves[j] = rand() % (MAX_CHAVE + 1);

        // k: quantidade de digitos necessarios para cobrir o intervalo da tabela
        int k = 1;
        for (long long v = n - 1; v >= 10; v /= 10) k++;
        long long base = 1;
        for (int j = 0; j < k; j++) base *= 10;

        // Pre-calcula posicoes da analise de digitos
        int posAbs[NUM_DIGITOS], posQuad[NUM_DIGITOS];
        escolherPosicoes(chaves, n, k, 1, posAbs);  // 1 = desvio absoluto
        escolherPosicoes(chaves, n, k, 2, posQuad); // 2 = desvio quadratico

        // Testa cada um dos 5 metodos
        for (int w = 0; w < 5; w++) {
            for (int  j = 0; j < n; j++) tabela[j] = 0;

            for (int j = 0; j < n; j++) {
                long long value = chaves[j];
                int h = 0;

                if (w == 0) h = hashDivisao(value, n);
                else if (w == 1) h = hashDobra(value, n, base);
                else if (w == 2) h = hashMultQuadrado(value, n, k, base);
                else if (w == 3) h = analiseDigitos(value, posAbs, k, n);
                else if (w == 4) h = analiseDigitos(value, posQuad, k, n);

                if (tabela[h]) {
                    colisoes[w]++;
                } else {
                    tabela[h] = 1;
                }
            }
        }


        printf("%-9d | %-10lld | %-10lld | %-10lld    | %-12lld | %-12lld\n", n, colisoes[0], colisoes[1], colisoes[2], colisoes[3], colisoes[4]);

        if (f) {
            fprintf(f, "%d;%lld;%lld;%lld;%lld;%lld\n",
                    n, colisoes[0], colisoes[1], colisoes[2], colisoes[3], colisoes[4]);
            fflush(f);
        }

        free(chaves);
        free(tabela);
    }

    if (f) fclose(f);
    printf("Dados copiados para hash.txt\n");
    return 0;
}


// Metodo da Divisao
long long hashDivisao(long long chave, int n) {
    long long result = chave % n;
    return result;
}

// Metodo da Dobra: soma blocos com a quantidade de digitos de m
int hashDobra(long long chave, int n, long long base) {
    long long soma = 0;
    while (chave > 0) {
        soma += chave % base;
        chave /= base;
    }
    return (int)(soma % n);
}

//  Metodo da Multiplicação (elevar ao quadrado e pegar os digitos do meio do quadrado)
// Seguindo o exemplo dado em aula
int hashMultQuadrado(long long chave, int n, int k, long long base) {
    if (chave == 0) return 0;

    unsigned long long quadrado = (unsigned long long)chave * (unsigned long long)chave;

    // Conta os digitos do quadrado
    int digitos = 0;
    unsigned long long aux = quadrado;
    while (aux > 0) {
        digitos++;
        aux /= 10;
    }

    // Se o quadrado tiver mais digitos do que k, remover os digitos da direita
    if (digitos > k) {
        int remover = (digitos - k) / 2;
        for (int i = 0; i < remover; i++) {
            quadrado /= 10;
        }
    }
    return (int)((quadrado % base) % n);
}

// Funcao 1: Conta a frequencia dos digitos em cada posicao e seleciona as k posicoes com menor desvio
void escolherPosicoes(long long chaves[], int n, int k, int tipo, int pos[]) {
    static int cont[NUM_DIGITOS][10];
    double desvio[NUM_DIGITOS];
    int utilizados[NUM_DIGITOS] = {0};
    double esperado = n / 10.0;

    // Zera contadores
    for (int j = 0; j < NUM_DIGITOS; j++) {
        for (int m = 0; m < 10; m++) {
            cont[j][m] = 0;
        }
    }

    // Conta frequencia dos digitos de todas as chaves
    for (int i = 0; i < n; i++) {
        long long x = chaves[i];
        for (int j = 0; j < NUM_DIGITOS; j++) {
            cont[j][x % 10]++;
            x /= 10;
        }
    }

    // Calcula o desvio para cada uma das 10 posicoes
    // tipo 1: desvio absoluto (|ni - n/10|)
    // tipo 2: desvio quadratico ((ni - n/10)^2)
    for (int j = 0; j < NUM_DIGITOS; j++) {
        desvio[j] = 0.0;
        for (int m = 0; m < 10; m++) {
            double diff = cont[j][m] - esperado;
            if (tipo == 1) {
                desvio[j] += fabs(diff);
            } else {
                desvio[j] += diff * diff;
            }
        }
    }

    // Seleciona as k posicoes com menor desvio
    for (int j = 0; j < k; j++) {
        int melhor = -1;
        for (int p = 0; p < NUM_DIGITOS; p++) {
            if (!utilizados[p] && (melhor == -1 || desvio[p] < desvio[melhor])) {
                melhor = p;
            }
        }
        utilizados[melhor] = 1;
        pos[j] = melhor;
    }

    // Ordena as posicoes escolhidas de forma crescente para extracao ordenada
    for (int i = 0; i < k - 1; i++) {
        for (int j = i + 1; j < k; j++) {
            if (pos[i] > pos[j]) {
                int aux = pos[i];
                pos[i] = pos[j];
                pos[j] = aux;
            }
        }
    }
}

// Funcao 2: Recebe a chave x e o vetor de posicoes, extraindo os digitos correspondentes
int analiseDigitos(long long x, int pos[], int k, int n) {
    long long end = 0;

    for (int j = 0; j < k; j++) {
        long long v = x;
        for (int i = 0; i < pos[j]; i++) {
            v /= 10;
        }
        end = end * 10 + (v % 10);
    }

    return (int)(end % n);
}



