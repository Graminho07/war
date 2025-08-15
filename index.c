#include <stdio.h>
#include <string.h>

#define MAX_CONT 5

struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    struct Territorio territorio[MAX_CONT];
    int total = 0;
    int cadastro;

    do {
        printf("Bem vindo ao War! Digite:\n");
        printf("1 - Cadastrar Continente\n");
        printf("2 - Listar Continentes\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &cadastro);
        limparBuffer();

        switch (cadastro) {
            case 1:
                printf("\nCadastrar Continente:\n");

                if (total < MAX_CONT) {
                    printf("Nome do Continente: ");
                    fgets(territorio[total].nome, 30, stdin);
                    territorio[total].nome[strcspn(territorio[total].nome, "\n")] = '\0';

                    printf("Cor do Continente: ");
                    fgets(territorio[total].cor, 10, stdin);
                    territorio[total].cor[strcspn(territorio[total].cor, "\n")] = '\0';

                    printf("Tropas: ");
                    scanf("%d", &territorio[total].tropas);
                    limparBuffer();

                    total++;
                    printf("\nContinente cadastrado com sucesso!\n");
                } else {
                    printf("\nArmazenamento cheio!\n");
                }
                printf("\nPressione enter para continuar: ");
                getchar();
                break;

            case 2:
                printf("\nListar Continentes:\n\n");

                if (total == 0) {
                    printf("Nenhum continente cadastrado.\n");
                } else {
                    for (int i = 0; i < total; i++) {
                        printf("Nome do Continente: %s\n", territorio[i].nome);
                        printf("Cor do Continente: %s\n", territorio[i].cor);
                        printf("Tropas: %d\n", territorio[i].tropas);
                        printf("\n");
                    }
                }
                printf("\nPressione enter para continuar: ");
                getchar();
                break;

            case 0:
                printf("Saindo do sistema.\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while (cadastro != 0);

    return 0;
}
