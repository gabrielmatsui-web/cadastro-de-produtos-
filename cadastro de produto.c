#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[50];
    int codigo;
    float preco;
} Produto;

void limpaBuffer();
int tamanho(FILE *arq);
void cadastrar(FILE *arq);
void consultar(FILE *arq);

void limpaBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int tamanho(FILE *arq) {
    fseek(arq, 0, SEEK_END);
    long bytes = ftell(arq);
    return bytes / sizeof(Produto);
}

void cadastrar(FILE *arq) {
    Produto p;

    printf("\n--- Cadastro de Produto ---\n");

    printf("Nome: ");
    fgets(p.nome, sizeof(p.nome), stdin);
    p.nome[strcspn(p.nome, "\n")] = '\0'; 
    printf("Codigo (inteiro): ");
    scanf("%d", &p.codigo);
    limpaBuffer();

    printf("Preco (float): ");
    scanf("%f", &p.preco);
    limpaBuffer();
    fseek(arq, 0, SEEK_END);
    fwrite(&p, sizeof(Produto), 1, arq);

    printf("\nProduto cadastrado com sucesso!\n");
}

void consultar(FILE *arq) {
    int indice;
    Produto p;

    printf("\nDigite o índice do produto: ");
    scanf("%d", &indice);
    limpaBuffer();

    int total = tamanho(arq);

    if (indice < 0 || indice >= total) {
        printf("\nÍndice inválido! Total de registros: %d\n", total);
        return;
    }

    fseek(arq, indice * sizeof(Produto), SEEK_SET);
    fread(&p, sizeof(Produto), 1, arq);

    printf("\n--- Produto [%d] ---\n", indice);
    printf("Nome  : %s\n", p.nome);
    printf("Codigo: %d\n", p.codigo);
    printf("Preco : %.2f\n", p.preco);
}

int main() {

    FILE *arq = fopen("estoque.bin", "r+b");

    if (!arq) {
        
        arq = fopen("estoque.bin", "w+b");
        if (!arq) {
            printf("Erro ao abrir/crear arquivo!\n");
            return 1;
        }
    }

    int opcao;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Cadastrar produto\n");
        printf("2. Consultar produto por índice\n");
        printf("3. Mostrar quantidade de registros\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limpaBuffer();

        switch (opcao) {
            case 1:
                cadastrar(arq);
                break;
            case 2:
                consultar(arq);
                break;
            case 3:
                printf("\nTotal de registros: %d\n", tamanho(arq));
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    fclose(arq);
    return 0;
}
