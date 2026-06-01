#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct No
{
    float valor;
    struct No *prox;
}No;

No *topo = NULL;
int tam = 0;

void add(float valor)
{
    // Instaciar o No
    No *novo = malloc(sizeof(No));
    novo->valor = valor;
    novo->prox = NULL;

    // Caso que não há nenhum No na pilha
    if (topo == NULL)
    {
        topo = novo;
        tam++;
        return;
    }
    novo->prox = topo;
    topo = novo;
    tam++;
}

float remover()
{
    No *lixo = topo;
    float valor = lixo->valor;
    topo = lixo->prox;
    free(lixo);
    tam--;
    return valor;
}

void imprimir()
{
    if (topo != NULL) 
    {
        No *aux = topo;
        printf("\nMostrando os Nós da Pilha:\n");
        printf("\n  Topo\n    |\n    v\n__________\n");
        while (aux != NULL)
        {
            printf("|  %.2f  |\n", aux->valor);
            aux = aux->prox;
        }
        printf("|_________|\n");
        return;
    }
    printf("\nPilha vaiza!\n");
}

int main()
{

    char op;
    do
    {
        printf("\n______________________________________\n");
        printf("|                 Pilha              |\n");
        printf("|____________________________________|\n");
        printf("| (1)   -        Inserir             |\n");
        printf("| (2)   -        Remover             |\n");
        printf("| (3)   -        Imprimir            |\n");
        printf("| (4)   -        Encerar             |\n");
        printf("|____________________________________|\n");
        printf("\nQual opção deseja realizar: ");
        scanf("%c", &op);
        getchar();

        if(op != '1' && op != '2' && op != '3' && op != '4')
            {
                do
                {
                    printf("Escolha uma opcao valida!\n");
                    printf("\nQual opção deseja realizar: ");
                    scanf("%c", &op);
                    getchar();
                } while (op != '1' && op != '2' && op != '3' && op != '4');
            }

        switch (op)
        {
        case '1':
            float valor;
            printf("Digite o valor a ser inserido: ");
            scanf("%f", &valor);
            getchar();
            add(valor);
            break;
        case '2':
            if (tam == 0) printf("\nPilha vazia!");
            else 
            {
                float valor = remover();
                printf("%.2f removido da fila!\n", valor);
            }
            break;
        case '3':
            imprimir();
            break;
        default:
            break;
        }
    }while (true);

    return 0;
}


