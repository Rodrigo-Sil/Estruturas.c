#include<stdio.h>
#include<stdlib.h>
#include<time.h>

typedef struct no{
	int chave, bal;
	struct no *esq, *dir, *pai;
} No;

void iniciar_No(No** pt, int x);
int ABB_altura(No *pt);
int eh_AVL(No *pt);
void rotacao_esq(No **pt, int* h, int* rotacoes);
void rotacao_dir(No **pt, int* h, int* rotacoes);
void rotacao_esq_remover(No** pt, int* h, int* rotacoes);
void rotacao_dir_remover(No** pt, int* h, int* rotacoes);
void balancear(No** pt, char r, int *h, int* rotacoes);
void AVL_inserir(int x, No** pt, int *h, int* rotacoes, int* nos);
void AVL_remover(int x, No** pt, int *h, int* rotacoes, int* nos);
int AVL_buscar(int x, No* pt);
int qtd_nos_AVL(No* pt);
void trocar(No** pt, No** ptu);
void testar_AVL(No* ptraiz, int* valores);


int main(){
    srand(time(NULL));
    int* valores = (int*)malloc(20000 * sizeof(int));

    No** arvoresAVL = (No**)malloc(1000 * sizeof(No*));

    for(int i = 0; i < 1000; i++){
        printf("Árvore numero %d:\n", i + 1);
        for(int j = 0; j < 20000; j++){
            valores[j] = (rand() % 100001);
        }
        testar_AVL(arvoresAVL[i], valores);
        printf("\n\n");
    }
}

void testar_AVL(No* ptraiz, int* valores){
    ptraiz = NULL;
    int nos = 0, h = 0, rotacoes = 0, i = 0;
    while(nos < 10000){
        AVL_inserir(valores[i], &ptraiz, &h, &rotacoes, &nos);
        i++;
    }

    int n = qtd_nos_AVL(ptraiz);
    printf("%d nos na arvore AVL\n", n);
    if(eh_AVL(ptraiz))printf("Ainda é uma AVL!\n");
    else printf("nao eh AVL\n");

    while(nos > 9000){
        i = rand() % 20000;
        AVL_remover(valores[i], &ptraiz, &h, &rotacoes, &nos);
        i++;
    }

    printf("%d nos na arvore, %d nos removidos\n", nos, n - nos);
    if(eh_AVL(ptraiz))printf("Continua sendo AVL!");
    else printf("nao eh mais AVL");

}

void iniciar_No(No** pt, int x){
    No* novo = (No*)malloc(sizeof(No));
    
    novo->chave = x;
    novo->esq = novo->dir = NULL;
    novo->bal = 0;
    
    *pt = novo;
}


int ABB_altura(No *pt){
    if(pt == NULL) return -1;
    
    int abb_esq = ABB_altura(pt->esq);
    int abb_dir = ABB_altura(pt->dir);
    
    if(abb_esq > abb_dir) return abb_esq + 1;
    else return abb_dir + 1;
}

int eh_AVL(No *pt){
    if(pt == NULL) return 1;
    
    int altEsq = ABB_altura(pt->esq);
    int altDir = ABB_altura(pt->dir);
    int bal = altDir - altEsq;

    if(bal > 1 || bal < -1) return 0;

    if(eh_AVL(pt->esq) && eh_AVL(pt->dir)) return 1;
    return 0;
}

int AVL_buscar(int x, No* pt){
    if(pt == NULL) return 0;
    else if(pt->chave == x) return 1;
    else if(x > pt->chave) return AVL_buscar(x, pt->dir);
    else return AVL_buscar(x, pt->esq);
}

void rotacao_dir(No **pt, int *h, int* rotacoes){
    No *ptu = (*pt)->esq;

    if(ptu->bal == -1){
        (*pt)->esq = ptu->dir;
        ptu->dir = *pt;
        *pt = ptu;
        (*pt)->dir->bal = 0;
        (*rotacoes)++;
    }else{
        No *ptv = ptu->dir;
        ptu->dir = ptv->esq;
        ptv->esq = ptu;
        (*pt)->esq = ptv->dir;
        ptv->dir = *pt;

        if(ptv->bal == 1){
            (*pt)->bal = 0;
            ptu->bal = -1;
        }
        else if(ptv->bal == 0){
            (*pt)->bal = 0;
            ptu->bal = 0;
        }
        else if(ptv->bal == -1){
            (*pt)->bal = 1;
            ptu->bal = 0;
        }
        *pt = ptv;
        *rotacoes += 2;
    }
    (*pt)->bal = 0;
    *h = 0;
}

void rotacao_esq(No **pt, int *h, int* rotacoes){
    No *ptu = (*pt)->dir;
    if(ptu->bal == 1){
        (*pt)->dir = ptu->esq;
        ptu->esq = *pt;
        *pt = ptu;
        (*pt)->esq->bal = 0;
        (*rotacoes)++;
    }else{
        No *ptv = ptu->esq;
        ptu->esq = ptv->dir;
        ptv->dir = ptu;
        (*pt)->dir = ptv->esq;
        ptv->esq = *pt;
        
        if(ptv->bal == 1){
            (*pt)->bal = -1;
            ptu->bal = 0;
        }
        else if(ptv->bal == 0){
            (*pt)->bal = 0;
            ptu->bal = 0;
        }
        else if(ptv->bal == -1){
            (*pt)->bal = 0;
            ptu->bal = 1;
        }

        *pt = ptv;
        *rotacoes += 2;
    }
    (*pt)->bal = 0;
    *h = 0;
}

void AVL_inserir(int x, No** pt, int* h, int* rotacoes, int* nos){
    if(*pt == NULL){
        iniciar_No(pt, x);
        *h = 1;
        (*nos)++;
    }else{
        if(x == (*pt)->chave) *h = 0;
        else if(x < (*pt)->chave){
            AVL_inserir(x, &(*pt)->esq, h, rotacoes, nos);
            if(*h == 1){
                if((*pt)->bal == 1){
                    (*pt)->bal = 0;
                    *h = 0;
                }
                else if((*pt)->bal == 0){
                    (*pt)->bal = -1;
                }
                else if((*pt)->bal == -1){
                    rotacao_dir(pt, h, rotacoes);
                    *h = 0;
                }
            }
        }else{
            AVL_inserir(x, &(*pt)->dir, h, rotacoes, nos);
            if(*h == 1){
                if((*pt)->bal == -1){
                    (*pt)->bal = 0;
                    *h = 0;
                }
                else if((*pt)->bal == 0){
                    (*pt)->bal = 1;
                }
                else if((*pt)->bal == 1){
                    rotacao_esq(pt, h, rotacoes);
                    *h = 0;
                }
            }
        }
    }
}

void rotacao_dir_remover(No** pt, int* h, int* rotacoes){
    No* ptu = (*pt)->esq;
    if(ptu->bal <= 0){
        (*pt)->esq = ptu->dir;
        ptu->dir = *pt;
        *pt = ptu;

        if(ptu->bal == -1){
            ptu->bal = 0;
            (*pt)->dir->bal = 0;
            *h = 1;
        }
        else{
            ptu->bal = 1;
            (*pt)->dir->bal = -1;
            *h = 0;
        }
        (*rotacoes)++;
    }else{
        No *ptv = ptu->dir;

        ptu->dir = ptv->esq;
        ptv->esq = ptu;
        (*pt)->esq = ptv->dir;
        ptv->dir = *pt;
        *pt = ptv;

        if(ptv->bal == 1){
            ptu->bal = -1;
            (*pt)->dir->bal = 0;
        }
        else if(ptv->bal == 0){
            ptu->bal = 0;
            (*pt)->dir->bal = 0;
        }
        else if(ptv->bal == -1){
            ptu->bal = 0;
            (*pt)->dir->bal = 1;
        }

        (*pt)->bal = 0;
        *h = 1;
        *rotacoes += 2;
    }
}

void rotacao_esq_remover(No** pt, int* h, int* rotacoes){
    No *ptu = (*pt)->dir;

    if (ptu->bal >= 0) {
        (*pt)->dir = ptu->esq;
        ptu->esq = *pt;
        *pt = ptu;

        if (ptu->bal == 1) {
            ptu->bal = 0;
            (*pt)->esq->bal = 0;
            *h = 1;
        } else {
            ptu->bal = -1;
            (*pt)->esq->bal = 1;
            *h = 0;
        }
        (*rotacoes)++;
    } else {
        No *ptv = ptu->esq;
        ptu->esq = ptv->dir;
        ptv->dir = ptu;
        (*pt)->dir = ptv->esq;
        ptv->esq = *pt;
        *pt = ptv;

        if(ptv->bal == 1){
            ptu->bal = 0;
            (*pt)->esq->bal = -1;
        }
        else if(ptv->bal == 0){
            ptu->bal = 0;
            (*pt)->esq->bal = 0;
        }
        else if(ptv->bal == -1){
            ptu->bal = 1;
            (*pt)->esq->bal = 0;
        }
        (*pt)->bal = 0;
        *h = 1;
        *rotacoes += 2;
    }
}

void balancear(No** pt, char r, int *h, int* rotacoes){
    if(*h == 1){
        if(r == 'D'){
            switch((*pt)->bal){
                case 1: (*pt)->bal = 0; break;
                case 0: (*pt)->bal = -1; *h = 0; break;
                case -1: rotacao_dir_remover(pt, h, rotacoes); break;
            }
        }else{
            switch((*pt)->bal){
                case -1: (*pt)->bal = 0; break;
                case 0: (*pt)->bal = 1; *h = 0; break;
                case 1: rotacao_esq_remover(pt, h, rotacoes); break;
            }
        }
    }
}

void trocar(No **pt, No **ptu){
    No *aux = *ptu;
    *ptu = *pt;
    *pt = aux;

    No *aux_esq = (*ptu)->esq;
    No *aux_dir = (*ptu)->dir;
    
    int aux_bal = (*ptu)->bal;

    (*ptu)->esq = (*pt)->esq;
    (*ptu)->dir = (*pt)->dir;
    (*ptu)->bal = (*pt)->bal;

    (*pt)->esq = aux_esq;
    (*pt)->dir = aux_dir;
    (*pt)->bal = aux_bal;
}

void AVL_remover(int x, No** pt, int *h, int* rotacoes, int* nos){
    if(*pt == NULL){
        *h = 0;
    }else{
        if(x < (*pt)->chave){
            AVL_remover(x, &(*pt)->esq, h, rotacoes, nos);
            balancear(pt, 'E', h, rotacoes);
        }else if(x > (*pt)->chave){
            AVL_remover(x, &(*pt)->dir, h, rotacoes, nos);
            balancear(pt, 'D', h, rotacoes);
        }else{
            No *aux = *pt;
            
            if((*pt)->esq == NULL){
                *pt = (*pt)->dir;
                *h = 1;
                
                free(aux);
                (*nos)--;
            }else{
                if((*pt)->dir == NULL){
                    *pt = (*pt)->esq;
                    *h = 1;

                    free(aux);
                    (*nos)--;
                }else{
                    No *s = (*pt)->dir;

                    if(s->esq == NULL){
                        s->esq = (*pt)->esq;
                        s->bal = (*pt)->bal;
                        *pt = s;
                        *h = 1;

                        free(aux);
                        (*nos)--;
                    }else{
                        No* paiS = *pt;

                        while(s->esq != NULL){
                            paiS = s;
                            s = s->esq;
                        }

                        trocar(pt, &paiS->esq);
                        AVL_remover(s->chave, &(*pt)->dir, h, rotacoes, nos);
                    }
                    balancear(pt, 'D', h, rotacoes);
                }
            }
        }
    }
}

int qtd_nos_AVL(No* pt){
    if(pt == NULL) return 0;
    else{
        int ptesq = qtd_nos_AVL(pt->esq);
        int ptdir = qtd_nos_AVL(pt->dir);
        return ptesq + ptdir + 1;
    }
}