#include<stdio.h>
#include<stdlib.h>
#include<time.h>

typedef struct no{
	int chave, bal;
	struct no *esq, *dir, *pai;
	char cor;
} No;

No* criar_no(int valor, No* externo);
No* criar_externo();
void inserir_RN(No* z, No** ptraiz, No* externo, int* rotacoes, int* nos);
void rota_RN(No* z, No** ptraiz, No* externo, int* rotacoes);
void rotacao_esq_RN(No* z, No** ptraiz, No* externo, int* rotacoes);
void rotacao_dir_RN(No* z, No** ptraiz, No* externo, int* rotacoes);
void RN_print(No* pt, No* externo);
int eh_RN(No* ptraiz, No* externo);
No* RN_buscar(No* pt, int chave, No* externo);
int verificar_RN(No* pt, No* externo);
int qtd_nos_RN(No* pt, No* externo);
void testar_RN(No* ptraiz, int* valores);



int main(){
    srand(time(NULL));
    int* valores = (int*)malloc(20000 * sizeof(int));

    No** arvoresRN = (No**)malloc(1000 * sizeof(No*));
    for(int i = 0; i < 1000; i++){
        printf("arvores numero %d:\n\n", i + 1);
        for(int i = 0; i < 20000; i++){
            valores[i] = (rand() % 100001) + 1;
        }
        testar_RN(arvoresRN[i], valores);
        printf("\n\n");
    }
}


void testar_RN(No* ptraiz, int* valores){
    No* externo = criar_externo();
    ptraiz = externo;
    int nos = 0, rotacoes = 0, i = 0;
    
    while(nos < 10000 && i < 20000){
        No* z = criar_no(valores[i], externo);
        inserir_RN(z, &ptraiz, externo, &rotacoes, &nos);
        i++;
    }

    int n = qtd_nos_RN(ptraiz, externo);
    printf("%d nos na arvore RN\n", n);
    if(eh_RN(ptraiz, externo))printf("eh RN, rotacoes = %d\n", rotacoes);
    else printf("nao eh RN\n");
}


int existe(No* ptraiz, int chave, No* externo){
    if(RN_buscar(ptraiz, chave, externo) != externo) return 1;
    else return 0;
}

No* criar_externo(){
    No* externo = (No*)malloc(sizeof(No));
    
    externo->chave = -1;
    externo->cor = 'N';
    externo->dir = externo->esq = externo->pai = externo;
    
    return externo;
}

No* criar_no(int valor, No* externo){
    No* novo = (No*)malloc(sizeof(No));
    
    novo->chave = valor;
    novo->esq = novo->dir = novo->pai = externo;
    novo->cor = 'R';
    
    return novo;
}

void RN_print(No* pt, No* externo) {
    if (pt != externo) {
        RN_print(pt->dir, externo);
        
        printf("%d(%c) ", pt->chave, pt->cor);
        
        RN_print(pt->esq, externo);
    }
}

void inserir_RN(No* z, No** ptraiz, No* externo, int* rotacoes, int* nos){
    No* y = externo;
    No* pt = *ptraiz;
    
    while(pt != externo){
        y = pt;
        if(z->chave == pt->chave){
            y = NULL; pt = externo;
        }else if(z->chave < pt->chave) pt = pt->esq;
        else pt = pt->dir;
    }
    
    if(y != NULL){
        z->pai = y;
        if(y == externo) *ptraiz = z;
        else if(z->chave < y->chave) y->esq = z;
        else y->dir = z;
        z->esq = z->dir = externo;
        z->cor = 'R';
        (*nos)++;
        rota_RN(z, ptraiz, externo, rotacoes);
    }
}

void rota_RN(No* z, No** ptraiz, No* externo, int* rotacoes){
    while(z->pai->cor == 'R'){
        if(z->pai == z->pai->pai->esq){
            No* y = z->pai->pai->dir;
            if(y->cor == 'R'){
                z->pai->cor = y->cor = 'N';
                z->pai->pai->cor = 'R';
                z = z->pai->pai;
            }else{
                if(z == z->pai->dir){
                    z = z->pai;
                    rotacao_esq_RN(z, ptraiz, externo, rotacoes);
                }
                z->pai->cor = 'N';
                z->pai->pai->cor = 'R';
                rotacao_dir_RN(z->pai->pai, ptraiz, externo, rotacoes);
            }
        }else{
            No* y = z->pai->pai->esq;
            if(y->cor == 'R'){
                z->pai->cor = y->cor = 'N';
                z->pai->pai->cor = 'R';
                z = z->pai->pai;
            }else{
                if(z == z->pai->esq){
                    z = z->pai;
                    rotacao_dir_RN(z, ptraiz, externo, rotacoes);
                }
                z->pai->cor = 'N';
                z->pai->pai->cor = 'R';
                rotacao_esq_RN(z->pai->pai, ptraiz, externo, rotacoes);
            }
        }
    }
    (*ptraiz)->cor = 'N';
}

void rotacao_esq_RN(No* z, No** ptraiz, No* externo, int* rotacoes){
    (*rotacoes)++;
    No* v = z->dir;
    z->dir = v->esq;
    
    if(v->esq != externo) v->esq->pai = z;
    v->pai = z->pai;
    if(z->pai == externo) *ptraiz = v;
    else if(z == z->pai->esq) z->pai->esq = v;
    else z->pai->dir = v;
    
    v->esq = z;
    z->pai = v;
}

void rotacao_dir_RN(No* z, No** ptraiz, No* externo, int* rotacoes){
    (*rotacoes)++;
    No* v = z->esq;
    z->esq = v->dir;
    
    if(v->dir != externo) v->dir->pai = z;
    v->pai = z->pai;
    if(z->pai == externo) *ptraiz = v;
    else if(z == z->pai->dir) z->pai->dir = v;
    else z->pai->esq = v;
    
    v->dir = z;
    z->pai = v;
}

int eh_RN(No* pt, No* externo){
    return verificar_RN(pt, externo);
}

int verificar_RN(No* pt, No* externo){
    if(pt == externo) return 1;
    
    int alt_esq = verificar_RN(pt->esq, externo);
    int alt_dir = verificar_RN(pt->dir, externo);
    
    if(alt_esq == 0 || alt_dir == 0 || alt_esq != alt_dir) return 0;
    
    if(pt->cor == 'N') return alt_esq + 1;
    else return alt_esq;
}

int qtd_nos_RN(No* pt, No* externo){
    if(pt == externo) return 0;
    else{
        int ptesq = qtd_nos_RN(pt->esq, externo);
        int ptdir = qtd_nos_RN(pt->dir, externo);
        return 1 + ptesq + ptdir;
    }
}

No* RN_buscar(No* pt, int chave, No* externo){
    if(pt == externo || pt->chave == chave) return pt;
    else if(pt->chave < chave) return RN_buscar(pt->dir, chave, externo);
    else return RN_buscar(pt->esq, chave, externo);
}
