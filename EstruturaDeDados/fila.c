#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct No
{
    float valor;
    struct No *prox;
}No;

No *inicio = NULL;
No *fim = NULL;
int tam = 0;

void add(float valor)
{
    // Intanciar o No
    No *novo = malloc(sizeof(No));
    novo->valor = valor;
    novo->prox = NULL;

    // Caso em que não há elementos na fila
    if (inicio == NULL)
    {
        inicio = novo;
        fim = novo;
        tam++;
        return;
    }
    // Caso em que há elementos na fila
    fim->prox = novo;
    fim = novo;
    tam++;
}

float remover()
{
    float valor;
    No *lixo = inicio;
    valor = lixo->valor;
    inicio = lixo->prox;

    // Caso haja apenas um no na fila
    if(inicio == NULL) fim = NULL;
    free(lixo);
    tam--;
    return valor;

}

void imprimir()
{
    if(inicio != NULL)
    {
        No *aux = inicio;
        printf("\nMostrando os Nós da Fila:\n");
        while (aux != NULL)
        {
            printf("[%.2f] -> ", aux->valor);
            aux = aux->prox;
        }
        printf("Null");
        return;
    }
    printf("\nFila vazia!");
}


int main()
{

    char op;
    do
    {
        printf("\n______________________________________\n");
        printf("|                  Fila              |\n");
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
            if (tam == 0) printf("\nFila vazia!");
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
