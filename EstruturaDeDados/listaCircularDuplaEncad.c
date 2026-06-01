#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct No{
    float valor;
    struct No *prox;
    struct No *ant;
}No;

No *inicio = NULL;
No *fim = NULL;
int tam = 0;

void adicionarPosicao(float valor, int pos)
{
    // Instanciar nó
    No *novo = malloc(sizeof(No));
    novo->valor = valor;
    novo->prox = NULL;
    novo->ant = NULL;

    if(pos >= 0 && pos <= tam)
    {
        // Caso em que não há nenhum nó na lista
        if(inicio == NULL)
        {
            novo->prox = novo;
            novo->ant = novo;
            inicio = novo;
            fim = novo;
        }
        // Caso em que adiciona no inicio
        else if (pos == 0)
        {
            novo->prox = inicio;
            novo->ant = fim;
            fim->prox = novo;
            inicio->ant = novo;
            inicio = novo;
        }
        // Caso em que adiciona no fim
        else if (pos == tam)
        {
            novo->prox = inicio;
            fim->prox = novo;
            novo->ant = fim;
            inicio->ant = novo;
            fim = novo;

        }
        // Caso em que adiciona no meio
        else
        {
            No *aux = inicio;
            for(int i = 0; i < pos-1; i++)
            {
                aux = aux->prox;
            }
            aux->prox->ant = novo;
            novo->prox = aux->prox;
            novo->ant = aux;
            aux->prox = novo;
        }

        tam++;
        
    }else 
    {
        printf("\nPosicao invalida - insercao nao realizada!\n");
    }
}
void adicionarOrdenado(float valor)
{
    // Instancia nó
    No *novo = malloc(sizeof(No));
    novo->valor = valor;
    novo->prox = NULL;
    novo->ant = NULL;

    // Caso em que não há nenhum nó na lista
    if (inicio == NULL)
    {
        inicio = novo;
        fim = novo; 
        novo->prox = novo;
        novo->ant = novo;
    }
    // Caso em que o adicionar é no inicio
    else if (valor < inicio->valor)
    {
        novo->prox = inicio;
        novo->ant = fim;
        inicio->ant = novo;
        fim->prox = novo;
        inicio = novo;

    }
    // Caso em que o adicionar é no fim
    else if (valor >= fim->valor)
    {
        novo->ant = fim;
        novo->prox = inicio;
        fim->prox = novo;
        inicio->ant = novo;
        fim = novo;
    }
    // Caso em que o adicionar é no meio
    else
    {
        No *aux = inicio;
        while (aux->prox != inicio && valor >= aux->prox->valor)
        {
            aux = aux->prox;
        }
        novo->prox = aux->prox;
        novo->ant = aux;
        novo->prox->ant = novo;
        aux->prox = novo;
    } 
    tam++;
}

int removerPosicao(int pos)
{
    if (pos < 0 || pos >= tam) return 0;
    else
    {
        No *lixo = inicio;
        // Caso em que há apenas um nó
        if (tam == 1)
        {
            inicio = NULL;
            fim = NULL;
            free(lixo);
        }
        /* 
        *  Caso em que o nó a ser removido está no início e 
        *  há mais de um nó na lista
        */
        else if (pos == 0)
        {
            inicio->prox->ant = fim;
            fim->prox = inicio->prox;
            inicio = inicio->prox;
            free(lixo);
        }
        /* 
        *  Caso em que o nó a ser removido está no fim e 
        *  há mais de um nó na lista
        */
        else if (pos == tam-1)
        {
            lixo = fim;
            inicio->ant = fim->ant;
            fim->ant->prox = inicio;
            fim = fim->ant;
            free(lixo);
        }
        // Caso em que o nó a ser removido está no meio
        else
        {
            No *aux = inicio;
            for (int i = 0; i < pos - 1; i++)
            {
                aux = aux->prox;
            }
            lixo = aux->prox;
            aux->prox = lixo->prox;
            lixo->prox->ant = aux;
            free(lixo); 
        }
        tam--;
        return 1;
    }
    
}

int removerOrdenado(float valor)
{
    if (inicio == NULL) return -1;
    else
    {
        No *lixo = inicio;
        // Caso que há apenas um nó e ele é o que é pra ser removido
        if (tam == 1 && valor == inicio->valor)
        {
            inicio = NULL;
            fim = NULL;
            free(lixo);
        }
        // Caso que há mais de um nó e o que vai ser removido está no início
        else if (tam > 1 && valor == inicio->valor)
        {
            inicio->prox->ant = fim;
            fim->prox = inicio->prox;
            inicio = inicio->prox;
            free(lixo);
        }
        // Caso que há mais de um nó e o que vai ser removido está no fim
        else if (tam > 1 && valor == fim->valor)
        {
            lixo = fim;
            inicio->ant = fim->ant;
            fim->ant->prox = inicio;
            fim = fim->ant;
            free(lixo);
        }
        // Caso que o que vai ser removido está no meio
        else
        {
            No *aux = inicio;
            while (aux->prox != inicio)
            {
                if (aux->prox->valor == valor)
                {
                    lixo = aux->prox;
                    aux->prox = lixo->prox;
                    lixo->prox->ant = aux;
                    free(lixo);
                    tam--;
                    return 1;
                }
                aux = aux->prox;
            }
            return 0;
        }
        tam--;
        return 1;
    }
}


void imprimir()
{
    if (inicio != NULL)
    {
        No * aux = inicio;
        printf("\nMostrando os Nós da Lista:\n");
        while (aux->prox != inicio)
        {
            printf("%.2f\n", aux->valor);
            aux = aux->prox;
        }
        printf("%.2f\n", aux->valor);
        printf("\n");
        return; 
    }
    printf("\nLista vazia!\n");
}

int main()
{
    char escolha;
    printf("Mostrando estado atual da lista:\n");
    imprimir();
    printf("_______________________________________________\n");
    printf("|  Qual tipo de Lista deseja inicializar       |\n");
    printf("|______________________________________________|\n");
    printf("|  (1) - Lista Numerica Ordenada [por valor]   |\n");
    printf("|  (2) - Lista Numerica Ordenada [por posicao] |\n");
    printf("|  (3) - Encerrar Programa                     |\n");
    printf("|______________________________________________|\n");
    printf("\n");
    scanf("%c", &escolha);
    getchar();

    if(escolha != '1' && escolha != '2' && escolha != '3')
    {
        do
        {
            printf("Escolha uma opcao valida!\n");
            scanf("%c", &escolha);
            getchar();
        }while (escolha != '1' && escolha != '2' && escolha != '3');
    }

    typedef enum
    {
        OP_INSERIR = '1',
        OP_REMOVER = '2', 
        OP_MOSTRAR = '3',
        OP_ENCERRAR = '4'
    }Operacao;
    
    switch (escolha)
    {
    case '1':
        do
        {
            char opcao;
            Operacao op;
            printf("__________________________________________\n");
            printf("| Qual operacao deseja realizar?          |\n");
            printf("|_________________________________________|\n");
            printf("| (1)   -    Inserir valor numerico       |\n");
            printf("| (2)   -    Remover valor numerico       |\n");
            printf("| (3)   -    Mostrar Lista                |\n");
            printf("| (4)   -    Encerrar Programa            |\n");
            printf("|_________________________________________|\n");
            printf("\n");
            scanf("%c", &opcao);
            getchar();

            if(opcao != '1' && opcao != '2' && opcao != '3' && opcao != '4')
            {
                do
                {
                    printf("Escolha uma opcao valida\n");
                    scanf("%c", &opcao);
                    getchar();
                } while (opcao != '1' && opcao != '2' && opcao != '3' && opcao != '4');
            }

            op = (Operacao)opcao;

            switch (op)
            {
            float valor;
            case OP_INSERIR:
                printf("Digite o valor numerico a ser inserido: ");
                scanf("%f", &valor);
                getchar();
                adicionarOrdenado(valor);
                break;
            case OP_REMOVER:
                printf("Digite o valor numerico a ser removido: ");
                scanf("%f", &valor);
                getchar();
                int result = removerOrdenado(valor);
                if(result == 1)
                {
                    printf("Nó: %.2f removido!\n", valor);
                }else if (result == 0)
                {
                    printf("Nó: %.2f nao está na lista!\n", valor);
                }else
                {
                    imprimir();
                }   
                break;
            case OP_MOSTRAR:
                imprimir();
                break;
            case OP_ENCERRAR:
                exit(0);
            }
        }while (true);
    case '2':
        do
        {
            char opcao;
            Operacao op;
            printf("__________________________________________\n");
            printf("| Qual operacao deseja realizar?          |\n");
            printf("|_________________________________________|\n");
            printf("| (1)   -    Inserir valor numerico       |\n");
            printf("| (2)   -    Remover valor numerico       |\n");
            printf("| (3)   -    Mostrar Lista                |\n");
            printf("| (4)   -    Encerrar Programa            |\n");
            printf("|_________________________________________|\n");
            printf("\n");
            scanf("%c", &opcao);
            getchar();

            if(opcao != '1' && opcao != '2' && opcao != '3' && opcao != '4')
            {
                do
                {
                    printf("Escolha uma opcao valida\n");
                    scanf("%c", &opcao);
                    getchar();
                } while (opcao != '1' && opcao != '2' && opcao != '3' && opcao != '4');
            }

            op = (Operacao)opcao;

            switch (op)
            {
            float valor;
            int pos;
            case OP_INSERIR:
                printf("Digite o valor numerico a ser inserido: ");
                scanf("%f", &valor);
                getchar();
                printf("Digite a posicao aonde o valor será inserido: ");
                scanf("%d", &pos);
                getchar();
                adicionarPosicao(valor, pos);
                break;
            case OP_REMOVER:
                printf("Digite a posicao do valor a ser removido: ");
                scanf("%d", &pos);
                getchar();
                int result = removerPosicao(pos);
                if (result == 1)
                {
                    printf("Nó da posicao %d foi removido!\n", pos);
                }
                else
                {
                    printf("\nPosicao invalida - remocao nao realizada!\n");
                }
                
                break;
            case OP_MOSTRAR:
                imprimir();
                break;
            case OP_ENCERRAR:
                exit(0);
            }
        }while (true);
        break;
    default:
        exit(0);
    }
        
        return 0;
    }
    


