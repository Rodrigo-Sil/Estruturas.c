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

void adicionarPosicao(float valor, int pos)
{
    if(pos >= 0 && pos <= tam)
    {
        // Instanciar nó
        No *novo = malloc(sizeof(No));
        novo->valor = valor;
        novo->prox = NULL;

        // Caso em que não há nenhum nó na lista
        if(inicio == NULL)
        {
            inicio = novo;
            fim = novo;
        }
        // Caso em que adiciona no inicio
        else if(pos == 0)
        {
            novo->prox = inicio;
            inicio = novo;
        }
        // Caso em que adiciona no fim
        else if(pos == tam)
        {
            fim->prox = novo;
            fim = novo;
        }
        // Caso em que adiciona no meio
        else
        {
            /*
            *  Cria aux e percorre a lista para adicionar o nó sem mudar o inicio e o fim.
            *  Para no nó anterior ao indice que vai ser adicionado o nó novo
            */
            No *aux = inicio;
            for(int i = 0; i < pos-1; i++)
            {
                aux = aux->prox;
            }
            novo->prox = aux->prox;
            aux->prox = novo;
        }

        tam++;
    }
    else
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

    // Caso em que não há nenhum nó na lista
    if(inicio == NULL)
    {
        inicio = novo;
        fim = novo;
    }
    // Caso em que o valor do nó a ser adicionado é menor que o valor do primeiro nó da lista
    else if(novo->valor < inicio->valor)
    {
        novo->prox = inicio;
        inicio = novo;
    }
    /* Caso em que valor do nó a ser adicionado é maior que o valor do último nó da lista ou
    *  igual. (Também trata caso em que há apenas um nó na lista onde fim e inicio apontam pra esse nó)
    */ 
    else if(novo->valor >= fim->valor)
    {
        fim->prox = novo;
        fim = novo;
    }
    // Caso em que o valor do nó a ser adicionado é no meio
    else{
        /*
        * Percorre a lista até encontrar a posição correta
        * para manter a ordenação crescente.
        */
        No *aux = inicio;
        while (aux->prox != NULL && novo->valor > aux->prox->valor)
        {
            aux = aux->prox;
        }
        novo->prox = aux->prox;
        aux->prox = novo;
    }

    tam++;
}


int removerPosicao(int pos)
{
    if(pos >= 0 && pos < tam)
    {   
        No *lixo = NULL;
        // Caso em que há apenas um nó
        if (tam == 1)
        {
            lixo = inicio;
            inicio = NULL;
            fim = NULL;
            free(lixo);
        }
        /* 
        *  Caso em que o nó a ser removido está no início e 
        *  há mais de um nó na lista
        */
        else if (tam > 1 && pos == 0)
        {
            lixo = inicio;
            inicio = lixo->prox;
            free(lixo);
        }
        /* 
        *  Caso em que o nó a ser removido está no fim e 
        *  há mais de um nó na lista
        */
        else if (tam > 1 && pos == tam-1)
        {
            No *aux = inicio;
            lixo = fim;
            for(int i = 0; i < pos-1; i++)
            {
                aux = aux->prox;
            }
            fim = aux;
            fim->prox = NULL;
            free(lixo);
        }
        // Caso em que o nó a ser removido está no meio
        else
        {
            No *aux = inicio;
            for(int i = 0; i < pos-1; i++)
            {
                aux = aux->prox;
            }
            lixo = aux->prox;
            aux->prox = lixo->prox;
            free(lixo);
        }
        tam--;
        return 1;
    }
    else
    {
        return 0;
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
        inicio = lixo->prox;
        lixo->prox = NULL;
        free(lixo);
    }
    // Caso que há mais de um nó e o que vai ser removido está no fim
    else if (tam > 1 && valor == fim->valor)
    {
        No *aux = inicio;
        lixo = fim;
        while (aux->prox != fim)
        {
            aux = aux->prox;
        }
        fim = aux;
        aux->prox = NULL;
        free(lixo);
    }
    // Caso que o que vai ser removido está no meio
    else
    {
        No *aux = inicio;

        while (aux->prox != NULL)
        {
            if(aux->prox->valor == valor)
            {
                lixo = aux->prox;
                aux->prox = lixo->prox;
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
    No * aux = inicio;
    if (aux != NULL)
    {
        printf("\nMostrando os Nós da Lista:\n");
        while (aux != NULL)
        {
            printf("%.2f\n", aux->valor);
            aux = aux->prox;
        }
        printf("\n");
        return; 
    }
    printf("\bLista vazia!\n");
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
    


