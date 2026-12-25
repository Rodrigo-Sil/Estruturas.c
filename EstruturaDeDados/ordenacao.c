#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void HEAPsubir(int* A, int i){
    int aux;
    int pai = i/2;
    if(pai > 0){
        if(A[pai] < A[i]){
            aux = A[pai];
            A[pai] = A[i];
            A[i] = aux;
            HEAPsubir(A, pai);
        }
    }
}

void HEAPdescer(int *A, int i, int n){
    int aux;
    int filho = 2 * i;
    if (filho <= n){
        if (filho < n){
            if(A[filho + 1] > A[filho]){
                filho += 1;
            }
        }

        if (A[i] < A[filho]){   
            aux = A[filho];
            A[filho] = A[i];
            A[i] = aux;
            HEAPdescer(A, filho, n);
        }
    }
}

void HEAPinserir(int *A, int novo, int n, int M){
    if (n < M){
        n += 1;
        A[0]++;
        A[n] = novo;
        HEAPsubir(A, n);
    } else {
        printf("overflow\n");
    }
}

void HEAPremover(int *A, int n){
    if (n > 0){
        printf("removendo %d\n", A[1]);
        A[1] = A[n];
        A[0] = A[0] - 1;
        n -=1;
        HEAPdescer(A, 1, n);
    } else {
        printf("underflow\n");
    }
}

void HEAPconstruir(int *A, int n){
    for(int i = n/2; i >= 1; i--){
        HEAPdescer(A, i, n);
    }
}

void HEAPsort(int *A, int n){
    HEAPconstruir(A, n);
    for(int i = n; i >= 2; i--){
        int aux = A[1];
        A[1] = A[i];
        A[i] = aux;
        HEAPdescer(A, 1, i - 1);
    }
}

void InsertionSort(int *A, int tamanho){
    for (int j = 2; j <= tamanho; j++){
        int chave = A[j];
        int i = j - 1;
        while(i >= 1 && A[i] > chave){
            A[i+1] = A[i];
            i--;
        }
        A[i+1] = chave;
    }
}

int main() {
    FILE *arquivo;
    int teste[] = {1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};
    int tam = 7;
    srand(time(NULL));
    struct timespec inicio, fim;
    long duracaoNano;
    for (int i = 0; i < tam; i++) {
        arquivo = fopen("saida.txt", "a");
        int alg = 1;
        int tamanho = teste[i];

        // ---------- Inicializar vetor ----------
        int vet[tamanho + 1];
        int B[tamanho+ 1];

        vet[0] = tamanho;
        for (int j = 1; j < tamanho + 1; j++) {
            int x = rand();
            vet[j] = x;
        }

        //---------------- HEAP Sort ----------------------------
        memcpy(B, vet, (tamanho + 1) * sizeof(int));
        clock_gettime(CLOCK_MONOTONIC, &inicio);
        HEAPsort(B, B[0]);
        clock_gettime(CLOCK_MONOTONIC, &fim);
        duracaoNano = (fim.tv_sec - inicio.tv_sec) * 1000000000L + (fim.tv_nsec - inicio.tv_nsec);
        fprintf(arquivo, "%d;%d;%ld\n", alg, tamanho, duracaoNano);

        alg++;

        //---------------- Insertion Sort ----------------------
        memcpy(B, vet, (tamanho + 1) * sizeof(int));
        clock_gettime(CLOCK_MONOTONIC, &inicio);
        InsertionSort(B, B[0]);
        clock_gettime(CLOCK_MONOTONIC, &fim);
        duracaoNano = (fim.tv_sec - inicio.tv_sec) * 1000000000L + (fim.tv_nsec - inicio.tv_nsec);
        fprintf(arquivo, "%d;%d;%ld\n", alg, tamanho, duracaoNano);

        fclose(arquivo);
    }
    return 0;
}