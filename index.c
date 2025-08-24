#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

// ===== Funções auxiliares =====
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

// ===== Sistema de Missões =====

// Sorteia uma missão e copia para o jogador
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int sorteio = rand() % totalMissoes;
    strcpy(destino, missoes[sorteio]);
}

// Exibe a missão no início do jogo
void exibirMissao(const char* missao, int jogador) {
    printf("\nJogador %d, sua missão é: %s\n", jogador, missao);
}

// Verifica se missão foi cumprida (versão simplificada)
int verificarMissao(char* missao, struct Territorio* mapa, int tamanho, const char* corJogador) {
    if (strcmp(missao, "Conquistar 2 territorios") == 0) {
        int conquistados = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                conquistados++;
            }
        }
        return conquistados >= 2;
    }

    if (strcmp(missao, "Eliminar cor vermelha") == 0) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "vermelha") == 0) {
                return 0; // ainda existe vermelho
            }
        }
        return 1; // eliminado
    }

    // Missões genéricas ainda não implementadas
    return 0;
}

// Libera memória
void liberarMemoria(struct Territorio* territorios, char** missoesJogadores, int numJogadores) {
    free(territorios);
    for (int i = 0; i < numJogadores; i++) {
        free(missoesJogadores[i]);
    }
    free(missoesJogadores);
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

    // Missoes predefinidas
    char* missoesDisponiveis[] = {
        "Conquistar 2 territorios",
        "Eliminar cor vermelha",
        "Manter pelo menos 3 tropas em um territorio",
        "Conquistar um territorio azul",
        "Eliminar todas as tropas de um adversario"
    };
    int totalMissoes = 5;

    // Jogadores
    int numJogadores = 2;
    char** missoesJogadores = (char**) malloc(numJogadores * sizeof(char*));
    char coresJogadores[2][10] = {"azul", "vermelha"}; // simplificação

    for (int i = 0; i < numJogadores; i++) {
        missoesJogadores[i] = (char*) malloc(100 * sizeof(char));
        atribuirMissao(missoesJogadores[i], missoesDisponiveis, totalMissoes);
        exibirMissao(missoesJogadores[i], i + 1);
    }

    int cadastrados = 0;
    int vencedor = -1;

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
                    printf("\nLimite de territorios atingido!\n");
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

                // Verificação de missões após cada jogada
                for (int j = 0; j < numJogadores; j++) {
                    if (verificarMissao(missoesJogadores[j], territorios, cadastrados, coresJogadores[j])) {
                        vencedor = j;
                    }
                }
                break;

            case 0:
                printf("\nSaindo do sistema...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

        if (vencedor != -1) {
            printf("\n🎉 Jogador %d venceu cumprindo sua missão: %s\n", vencedor + 1, missoesJogadores[vencedor]);
            break;
        }

    } while (opcao != 0);

    liberarMemoria(territorios, missoesJogadores, numJogadores);
    return 0;
}