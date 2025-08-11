#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include "Habilidades/habilidades.h"

#ifdef _WIN32
    #define LIMPAR_TELA() system("cls")
#else
    #define LIMPAR_TELA() system("clear")
#endif

#define MIN_VIDA_JOGADOR 100
#define MAX_VIDA_JOGADOR 300
#define MIN_DANO_JOGADOR 40
#define MAX_DANO_JOGADOR 80

#define TAMANHO_HABILIDADE 101
#define TAMANHO_NOME_JOGADOR 51
#define ENERGIA_INICIAL 5
#define CUSTO_ATAQUE_NORMAL 1
#define CUSTO_ATAQUE_ESPECIAL 3

#define MIN_VIDA_BOSS 250
#define MAX_VIDA_BOSS 500
#define MIN_DANO_BOSS 40
#define MAX_DANO_BOSS 80

typedef struct {
    unsigned int vida;
    unsigned int dano;
    unsigned int energia;
    char *nome;
} Boss;

typedef struct {
    unsigned int vida;
    unsigned int dano;
    unsigned int energia;
    unsigned int id_habilidade;
    char *nome, *habilidade;
} Jogador;

unsigned int sorteia_atributos(int min, int max) {
    if(min == 0) {
        return rand() % max;
    } 
    return (rand() % (max - min + 1)) + min;
}

void fimJogo() {
    printf("!========== Marvel-2025 ==========!\n\n");
}

void inicioJogo() {
    printf("!========== Marvel -> Hulk ataca! ==========!\n\n");
    printf("Aperte \'Enter\' para jogar ");
    getchar();
}

void listaHabilidades() {
    LIMPAR_TELA();
    printf("!========== lista de Habilidades ==========!\n\n");
    printf("Habilidade 1 =>\n");
    printf("50%% de chance do dano base aumentar\nse o dano for par e > 50, add + 20\nse o dano for par e < 50 multiplica por 2.\n\n");
    printf("Habilidade 2 =>\n");
    printf("Causa dano leve (10) e o oponente fica uma rodada sem jogar.\n\n");
    printf("Habilidade 3 =>\n");
    printf("Sorteia um número, se este for divisivel por 10 causa 500 de dano\ncaso contrário causa 10 de dano e o oponente ganha + 20 de dano.\n\n");
    printf("Aperte \'Enter\' para voltar ");
    getchar();
    getchar();
}

void resultado(bool result) {
    //LIMPAR_TELA();
    if(result) {
        printf("\nVocê ganhou !!!\n");
    }else {
        printf("\nPerdeu bocó kkkkkk\n");
    }
    printf("Aperte \'Enter\' para voltar ");
    getchar();
}

void habilidades_disponiveis(Jogador *player) {
    char habilidades[][TAMANHO_HABILIDADE] = {
        "Habilidade 1",
        "Habilidade 2",
        "Habilidade 3",
    };

    int tamanhoArray = sizeof(habilidades) / sizeof(habilidades[0]);
    int sortHabilidade = sorteia_atributos(0, tamanhoArray);

    player->id_habilidade = sortHabilidade;

    player->habilidade = (char*) malloc((strlen(habilidades[sortHabilidade]) + 1) * sizeof(char));

    if(player->habilidade == NULL) {
        printf("Erro ao alocar memória.\n");
        exit(1);
    }
    strcpy(player->habilidade, habilidades[sortHabilidade]);
}

void definir_atributos_bot(Boss *bot) {
    bot->nome = (char*) malloc(5 * sizeof(char));

    if(bot->nome == NULL) {
        printf("Erro ao alocar memória.\n");
        exit(1);
    }

    strcpy(bot->nome, "Hulk");

    bot->vida = sorteia_atributos(MIN_VIDA_BOSS, MAX_VIDA_BOSS);
    bot->dano = sorteia_atributos(MIN_DANO_BOSS, MAX_DANO_BOSS);
    bot->energia = ENERGIA_INICIAL;
}

void definir_atributos_jogador(Jogador *player) {
    player->vida = sorteia_atributos(MIN_VIDA_JOGADOR, MAX_VIDA_JOGADOR);
    player->dano = sorteia_atributos(MIN_DANO_JOGADOR, MAX_DANO_JOGADOR);
    player->energia = ENERGIA_INICIAL;
    
    habilidades_disponiveis(player);
}

void nome_jogador(Jogador *player) {
    char nome[TAMANHO_NOME_JOGADOR];
    printf("\nInsira o nome do seu personagem => ");
    scanf(" %50[^\n]", nome);

    player->nome = (char*) malloc((strlen(nome) + 1) * sizeof(char));

    if(player->nome == NULL) {
        printf("Erro ao alocar memória.\n");
        exit(1);
    } 
    
    strcpy(player->nome, nome);
    getchar();
}

void jogo(Boss *bot, Jogador *player) {
    int rodada = 1;
    while(bot->vida > 0 && player->vida > 0) {
        int opcao;
        printf("!========== Campo de Batalha ==========!\n\n");
        printf("Vida do Hulk: [%d]      Vida de %s: [%d]\n", bot->vida, player->nome, player->vida);
        printf("\nEnergia:  Bot => (%d!)    Jogador => (%d!)\n\n", bot->energia, player->energia);

        printf("Rodada %d\n", rodada);

        if(rodada % 2 != 0) {
            printf("Vez do jogador!\n\n");
            printf("Ações disponiveis:\n1- Ataque normal    Energia: (%d!)  Dano: (%d)\n2- %s   Energia: (%d!)\n3- Lista das habilidades\n\n", CUSTO_ATAQUE_NORMAL, player->dano, player->habilidade ,CUSTO_ATAQUE_ESPECIAL);
            do{
                printf("Escolha uma opcao => ");
                if(scanf("%d", &opcao) != 1) {
                    opcao = 0;
                    while(getchar() != '\n');
                }

                if(opcao == 3) {
                    listaHabilidades();
                    opcao = -1;
                }
            }while(opcao != -1 && opcao != 1 && opcao != 2 && opcao != 3);

            if(opcao == -1) {
                rodada--;
            }else {
                if(player->energia < CUSTO_ATAQUE_NORMAL) {
                    printf("Energia insuficiente!\n");
                }else if(opcao == 1) {
                    if(player->energia >= CUSTO_ATAQUE_NORMAL) {
                        player->energia -= CUSTO_ATAQUE_NORMAL;
                        printf("Ataque normal...Vaiii  -%d de vida\n", player->dano);
                        if(bot->vida < player->dano) {
                            bot->vida = 0;
                        }else {
                            bot->vida -= player->dano;
                        }
                        getchar();
                    }
                }else if(opcao == 2) {
                    if(player->energia >= CUSTO_ATAQUE_ESPECIAL) {
                        player->energia -= CUSTO_ATAQUE_ESPECIAL;

                        int habilidade = redirecionaHabilidade(player->id_habilidade);
                        if(player->id_habilidade == 2 && habilidade < MAX_VIDA_BOSS) {
                            bot->dano += habilidade;
                            habilidade/=2;
                        }

                        printf("Ataque especial...Vaiii  -%d de vida\n", habilidade);

                        if(player->id_habilidade == 1) {
                            rodada++;
                            printf("O oponente não pode jogar por 1 rodada...\n");
                        }

                        if(bot->vida < habilidade) {
                            bot->vida = 0;
                        }else {
                            bot->vida -= habilidade;
                        }
                        getchar();
                    }else {
                        printf("Energia insulficiente para o ataque especial.\n");
                        printf("Ataque normal realizado... -%d de vida\n", player->dano);
                        if(bot->vida < player->dano) {
                            bot->vida = 0;
                        }else {
                            bot->vida -= player->dano;
                        }
                        getchar();
                    }
                }
                player->energia++;
            }   
        }else {
            printf("Vez do oponente!\n");
            if(bot->energia >= CUSTO_ATAQUE_NORMAL) {
                bot->energia -= CUSTO_ATAQUE_NORMAL+1;
                printf("Hulk Esmagaaa!!!  -%d de vida\n", bot->dano);
                if(player->vida < bot->dano) {
                        player->vida = 0;
                    }else {
                        player->vida -= bot->dano;
                    }
            }else {
                printf("Energia insuficiente!\n");
            }
            bot->energia++;
        }
        if(opcao != -1) {
            getchar();
        }
        LIMPAR_TELA();
        rodada++;

        if(player->vida == 0) {
            resultado(false);
            break;
        }
        if(bot->vida == 0) {
            resultado(true);
            break;
        }
    }
}

void tutorial(char nome[]) {
    printf("\n!========== Derrote o %s para vencer o jogo! ==========!\n\n", nome);
    printf("Clique \'Enter\' para continuar! ");
    getchar();
}

int main() {
    setlocale(LC_ALL, "pt_BR.UTF-8");
    srand(time(NULL));

    bool tutorial_concluido = false;
    bool jogar_novamente = true;
    char resposta;

    LIMPAR_TELA();

    Jogador player;
    Boss bot;

    do{
        definir_atributos_jogador(&player);
        definir_atributos_bot(&bot);

        inicioJogo();

        nome_jogador(&player);

        if(!tutorial_concluido) {
            tutorial(bot.nome);
            tutorial_concluido = true;
        }

        LIMPAR_TELA();

        jogo(&bot, &player);

        free(player.habilidade);
        free(player.nome);
        free(bot.nome);

        printf("\nDeseja jogar novamente? (1-Sim | 0-Não): ");
        scanf(" %c", &resposta);

        if(resposta == '1') {
            jogar_novamente = true;
        }else {
            jogar_novamente = false;
        }
        LIMPAR_TELA();
    }while(jogar_novamente);

    fimJogo();
    
    return 0;
}