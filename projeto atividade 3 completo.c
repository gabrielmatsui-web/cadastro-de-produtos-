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
void excluir(FILE *arq);
void gerarRelatorio(FILE *arq);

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

    printf("Codigo: ");
    scanf("%d", &p.codigo);
    limpaBuffer();

    printf("Preco: ");
    scanf("%f", &p.preco);
    limpaBuffer();

    fseek(arq, 0, SEEK_END);
    fwrite(&p, sizeof(Produto), 1, arq);

    printf("\nProduto cadastrado!\n");
}

void consultar(FILE *arq) {
    int indice;
    Produto p;

    printf("\nDigite o índice: ");
    scanf("%d", &indice);
    limpaBuffer();

    int total = tamanho(arq);

    if (indice < 0 || indice >= total) {
        printf("\nÍndice inválido! Total: %d\n", total);
        return;
    }

    fseek(arq, indice * sizeof(Produto), SEEK_SET);
    fread(&p, sizeof(Produto), 1, arq);

    printf("\n--- Produto [%d] ---\n", indice);
    printf("Nome  : %s\n", p.nome);
    printf("Codigo: %d\n", p.codigo);
    printf("Preco : %.2f\n", p.preco);
}

void excluir(FILE *arq) {
    int indice;
    printf("\nÍndice para excluir: ");
    scanf("%d", &indice);
    limpaBuffer();

    int total = tamanho(arq);

    if (indice < 0 || indice >= total) {
        printf("Índice inválido!\n");
        return;
    }

    Produto *vet = malloc(total * sizeof(Produto));

    rewind(arq);
    fread(vet, sizeof(Produto), total, arq);

    for (int i = indice; i < total - 1; i++) {
        vet[i] = vet[i + 1];
    }

    freopen("estoque.bin", "w+b", arq);
    fwrite(vet, sizeof(Produto), total - 1, arq);

    free(vet);

    printf("\nItem excluído!\n");
}

void gerarRelatorio(FILE *arq) {
    FILE *txt = fopen("relatorio.txt", "w");
    if (!txt) return;

    int total = tamanho(arq);
    Produto p;

    rewind(arq);

    fprintf(txt, "=== RELATORIO DE PRODUTOS ===\n\n");

    for (int i = 0; i < total; i++) {
        fread(&p, sizeof(Produto), 1, arq);
        fprintf(txt, "Produto %d:\n", i);
        fprintf(txt, "Nome  : %s\n", p.nome);
        fprintf(txt, "Codigo: %d\n", p.codigo);
        fprintf(txt, "Preco : %.2f\n\n", p.preco);
    }

    fclose(txt);
}

int main() {

    FILE *arq = fopen("estoque.bin", "r+b");

    if (!arq)
        arq = fopen("estoque.bin", "w+b");

    int opcao;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Cadastrar produto\n");
        printf("2. Consultar produto por índice\n");
        printf("3. Mostrar quantidade de registros\n");
        printf("4. Excluir item\n");
        printf("5. Gerar relatório .txt\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limpaBuffer();

        switch (opcao) {
            case 1: cadastrar(arq); break;
            case 2: consultar(arq); break;
            case 3: printf("\nTotal: %d\n", tamanho(arq)); break;
            case 4: excluir(arq); break;
            case 5: gerarRelatorio(arq); break;
        }

    } while (opcao != 0);

    fclose(arq);
    return 0;
}
