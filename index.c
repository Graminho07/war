#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void listar(struct Territorio* territorios, int total) {
    printf("\nListar Territorios:\n\n");

    if (total == 0) {
        printf("Nenhum territorio cadastrado.\n");
    } else {
        for (int i = 0; i < total; i++) {
            printf("Territorio %d:\n", i + 1);
            printf("Nome: %s\n", territorios[i].nome);
            printf("Cor: %s\n", territorios[i].cor);
            printf("Tropas: %d\n\n", territorios[i].tropas);
        }
    }
    printf("Pressione enter para continuar: ");
    getchar();
}

void atacar(struct Territorio* atacante, struct Territorio* defensor) {
    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("\n%s (%s) ataca %s (%s)!\n",
           atacante->nome, atacante->cor,
           defensor->nome, defensor->cor);

    printf("Dado Atacante: %d | Dado Defensor: %d\n", dadoAtacante, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("Atacante venceu! %s agora pertence a %s.\n",
               defensor->nome, atacante->cor);
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas / 2;
    } else {
        printf("Defensor resistiu! %s perde uma tropa.\n", atacante->nome);
        atacante->tropas--;
    }
    printf("\nPressione enter para continuar: ");
    getchar();
}

int main() {
    srand(time(NULL));
    int total;
    int opcao;

    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &total);
    limparBuffer();

    struct Territorio* territorios = (struct Territorio*) calloc(total, sizeof(struct Territorio));

    if (territorios == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    int cadastrados = 0;

    do {
        printf("\nBem vindo ao War! Digite:\n");
        printf("1 - Cadastrar Territorio\n");
        printf("2 - Listar Territorios\n");
        printf("3 - Atacar Territorio\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                if (cadastrados < total) {
                    printf("\nCadastrar Territorio:\n");

                    printf("Nome: ");
                    fgets(territorios[cadastrados].nome, 30, stdin);
                    territorios[cadastrados].nome[strcspn(territorios[cadastrados].nome, "\n")] = '\0';

                    printf("Cor: ");
                    fgets(territorios[cadastrados].cor, 10, stdin);
                    territorios[cadastrados].cor[strcspn(territorios[cadastrados].cor, "\n")] = '\0';

                    printf("Tropas: ");
                    scanf("%d", &territorios[cadastrados].tropas);
                    limparBuffer();

                    cadastrados++;
                    printf("\nTerritorio cadastrado com sucesso!\n");
                } else {
                    printf("\nLimite de territórios atingido!\n");
                }
                printf("\nPressione enter para continuar: ");
                getchar();
                break;

            case 2:
                listar(territorios, cadastrados);
                break;

            case 3:
                if (cadastrados < 2) {
                    printf("\nE necessario pelo menos 2 territorios cadastrados!\n");
                } else {
                    listar(territorios, cadastrados);
                    int iAtacante, iDefensor;

                    printf("Escolha o numero do territorio atacante: ");
                    scanf("%d", &iAtacante);
                    printf("Escolha o numero do territorio defensor: ");
                    scanf("%d", &iDefensor);
                    limparBuffer();

                    if (iAtacante >= 1 && iAtacante <= cadastrados &&
                        iDefensor >= 1 && iDefensor <= cadastrados &&
                        iAtacante != iDefensor) {
                        atacar(&territorios[iAtacante - 1], &territorios[iDefensor - 1]);
                    } else {
                        printf("\nOpcao invalida!\n");
                        printf("Pressione enter para continuar: ");
                        getchar();
                    }
                }
                break;

            case 0:
                printf("\nSaindo do sistema...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    free(territorios);
    return 0;
}
