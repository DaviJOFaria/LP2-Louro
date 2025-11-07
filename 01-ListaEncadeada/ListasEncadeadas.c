#include <stdio.h>
#include <stdlib.h>

typedef struct celula {
    int conteudo;
    struct celula *prox;
} celula;

void imprime(celula *le) {
    if (le == NULL) {
        printf("[Vazia]");
        return;
    }
    celula *p;
    for (p = le; p != NULL; p = p->prox) {
        printf("[%d]", p->conteudo);
        if (p->prox != NULL) {
            printf(", ");
        }
    }
}

void adiciona_multiplos(celula **head, int n) {
    int i, num;
    celula *nova;

    printf("\n1. Insercao SEM Sentinela\n");

    for (i = 0; i < n; i++) {
        printf("  Digite o %d numero: ", i + 1);
        if (scanf("%d", &num) != 1) {
            fprintf(stderr, "Erro\n");
            break;
        }

        nova = (celula *)malloc(sizeof(celula));
        if (nova == NULL) {
            fprintf(stderr, "Erro\n");
            break;
        }

        nova->conteudo = num;
        nova->prox = *head;
        *head = nova;
    }

    printf("Conteudo final da lista: ");
    imprime(*head);
    printf("\n");
}

void insere_vetor(celula *head, int v[], int n) {
    int i;
    celula *nova;
    
    if (head == NULL) {
        fprintf(stderr, "Erro\n");
        return;
    }

    printf("\n2. Insercao COM Sentinela\n");
    printf("Vetor de entrada: [");
    for(i=0; i<n; i++) {
        printf("%d%s", v[i], i < n - 1 ? ", " : "");
    }
    printf("]\n");

    for (i = n - 1; i >= 0; i--) {
        nova = (celula *)malloc(sizeof(celula));
        if (nova == NULL) {
            fprintf(stderr, "Erro\n");
            break;
        }
        
        nova->conteudo = v[i];
        nova->prox = head->prox;
        head->prox = nova;
    }

    printf("Conteudo final da lista (apos sentinela): ");
    imprime(head->prox); 
    printf("\n");
}

void libera_lista(celula *head) {
    celula *atual = head;
    celula *proximo;
    while (atual != NULL) {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
}

int main() {
    celula *lista1 = NULL;
    adiciona_multiplos(&lista1, 3);
    
    celula sentinela; 
    sentinela.prox = NULL; 
    sentinela.conteudo = -1; 

    int vetor_dados[] = {10, 20, 30};
    int tam_vetor = 3;
    
    insere_vetor(&sentinela, vetor_dados, tam_vetor);

    libera_lista(lista1);
    
    libera_lista(sentinela.prox);

    return 0;
}