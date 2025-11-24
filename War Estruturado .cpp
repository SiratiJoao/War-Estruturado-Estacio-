#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// -------------------------------------------
// STRUCTS
// -------------------------------------------
typedef struct {
    char nome[30];
    char corJogador[20];
    int tropas;
} Territorio;

typedef struct {
    char descricao[100];
    int (*condicaoVitoria)(Territorio*, int);
} Missao;

// -------------------------------------------
// FUNÇÕES AUXILIARES
// -------------------------------------------
void ordenarDesc(int *v, int n) {
    for(int i = 0; i < n; i++)
        for(int j = i+1; j < n; j++)
            if(v[j] > v[i]) {
                int tmp = v[i];
                v[i] = v[j];
                v[j] = tmp;
            }
}

// -------------------------------------------
// ATAQUE ENTRE TERRITÓRIOS
// -------------------------------------------
void atacar(Territorio *atacante, Territorio *defensor) {
    if(atacante->tropas < 2) {
        printf("\nO território atacante precisa de ao menos 2 tropas!\n");
        return;
    }

    int dadosAtacante = (atacante->tropas > 3) ? 3 : atacante->tropas - 1;
    int dadosDefensor = (defensor->tropas >= 2) ? 2 : 1;

    int *rolagemA = calloc(dadosAtacante, sizeof(int));
    int *rolagemD = calloc(dadosDefensor, sizeof(int));

    printf("\nAtacante lança %d dados.\n", dadosAtacante);
    printf("Defensor lança %d dados.\n", dadosDefensor);

    for(int i = 0; i < dadosAtacante; i++) {
        rolagemA[i] = rand() % 6 + 1;
        printf("Dado atacante %d: %d\n", i+1, rolagemA[i]);
    }

    for(int i = 0; i < dadosDefensor; i++) {
        rolagemD[i] = rand() % 6 + 1;
        printf("Dado defensor %d: %d\n", i+1, rolagemD[i]);
    }

    ordenarDesc(rolagemA, dadosAtacante);
    ordenarDesc(rolagemD, dadosDefensor);

    int comparacoes = (dadosAtacante < dadosDefensor) ? dadosAtacante : dadosDefensor;

    for(int i = 0; i < comparacoes; i++) {
        if(rolagemA[i] > rolagemD[i]) {
            defensor->tropas--;
            printf("\nDefensor perde 1 tropa!\n");
        } else {
            atacante->tropas--;
            printf("\nAtacante perde 1 tropa!\n");
        }
    }

    free(rolagemA);
    free(rolagemD);
}

// -------------------------------------------
// MISSÃO – Exemplo: Conquistar todos territórios
// -------------------------------------------
int vencerTodos(Territorio *mapa, int total) {
    for(int i = 0; i < total; i++)
        if(strcmp(mapa[i].corJogador, "Jogador") != 0)
            return 0;
    return 1;
}

// -------------------------------------------
// EXIBIR MAPA
// -------------------------------------------
void exibirMapa(Territorio *mapa, int total) {
    printf("\n----- MAPA -----\n");
    for(int i = 0; i < total; i++) {
        printf("%d) %s | Jogador: %s | Tropas: %d\n",
            i, mapa[i].nome, mapa[i].corJogador, mapa[i].tropas);
    }
    printf("----------------\n");
}

// -------------------------------------------
// MENU PRINCIPAL
// -------------------------------------------
int main() {
    srand(time(NULL));

    int totalTerritorios;
    printf("Quantos territórios deseja cadastrar? ");
    scanf("%d", &totalTerritorios);
    getchar();

    Territorio *mapa = malloc(totalTerritorios * sizeof(Territorio));

    printf("\n--- Cadastro de Territórios ---\n");

    for(int i = 0; i < totalTerritorios; i++) {
        printf("\nNome do território %d: ", i);
        fgets(mapa[i].nome, 30, stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = 0;

        printf("Cor/Jogador que controla: ");
        fgets(mapa[i].corJogador, 20, stdin);
        mapa[i].corJogador[strcspn(mapa[i].corJogador, "\n")] = 0;

        printf("Número de tropas: ");
        scanf("%d", &mapa[i].tropas);
        getchar();
    }

    // Criando missão
    Missao m;
    strcpy(m.descricao, "Conquistar todos os territórios do mapa.");
    m.condicaoVitoria = vencerTodos;

    int opcao;

    do {
        printf("\n========== MENU ==========\n");
        printf("1 - Exibir mapa\n");
        printf("2 - Realizar ataque\n");
        printf("3 - Verificar missão\n");
        printf("0 - Sair\n");
        printf("==========================\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if(opcao == 1) {
            exibirMapa(mapa, totalTerritorios);
        }

        else if(opcao == 2) {
            int a, d;
            exibirMapa(mapa, totalTerritorios);
            printf("\nEscolha o território atacante: ");
            scanf("%d", &a);
            printf("Escolha o território defensor: ");
            scanf("%d", &d);

            if(a >= 0 && a < totalTerritorios && d >= 0 && d < totalTerritorios)
                atacar(&mapa[a], &mapa[d]);
            else
                printf("Índice inválido!\n");
        }

        else if(opcao == 3) {
            printf("\nMissão: %s\n", m.descricao);
            if(m.condicaoVitoria(mapa, totalTerritorios))
                printf("MISSÃO CUMPRIDA! VOCÊ VENCEU!\n");
            else
                printf("Você ainda não cumpriu a missão.\n");
        }

    } while(opcao != 0);

    free(mapa);
    printf("\nJogo encerrado!\n");
    return 0;
}
