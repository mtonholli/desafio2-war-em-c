#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


/* Definicao da struct Territorio */
typedef struct {
    char nome[30];   // nome do territorio
    char cor[10];    // cor do exercito / dono do territorio
    int tropas;      // quantidade de tropas
} Territorio;

/* Prototipos das funcoes */
Territorio* alocarMapa(int n);
void cadastrarTerritorios(Territorio* mapa, int n);
void exibirTerritorios(const Territorio* mapa, int n);
void atacar(Territorio* atacante, Territorio* defensor);
void liberarMemoria(Territorio* mapa);

int lerInteiro(const char* mensagem, int min, int max);

int main(void) {
    srand((unsigned int)time(NULL)); // garante aleatoriedade nas rolagens

    printf("=== SIMULACAO DE ATAQUES ENTRE TERRITORIOS ===\n\n");

    /* Solicita ao usuario quantos territorios ele quer criar */
    int total = lerInteiro("Informe o numero de territorios a cadastrar (min 2): ", 2, 1000);

    /* Aloca dinamicamente o mapa (vetor de Territorio) */
    Territorio* mapa = alocarMapa(total);
    if (mapa == NULL) {
        fprintf(stderr, "Erro: falha na alocacao de memoria.\n");
        return 1;
    }

    /* Cadastro inicial dos territorios */
    cadastrarTerritorios(mapa, total);

    /* Loop principal: permite realizar ataques ate o usuario encerrar */
    int opcao;
    do {
        printf("\nMenu:\n");
        printf("1 - Exibir territorios\n");
        printf("2 - Realizar ataque\n");
        printf("0 - Sair\n");
        opcao = lerInteiro("Escolha uma opcao: ", 0, 2);

        if (opcao == 1) {
            exibirTerritorios(mapa, total);
        } else if (opcao == 2) {
            /* Exibe mapa para o usuario escolher indices validos */
            exibirTerritorios(mapa, total);

            int idxAtacante = lerInteiro("Indice do territorio atacante: ", 1, total) - 1;
            int idxDefensor = lerInteiro("Indice do territorio defensor: ", 1, total) - 1;

            /* Validacoes: nao atacar a si mesmo e nao atacar territorio da mesma cor */
            if (idxAtacante == idxDefensor) {
                printf("Erro: o atacante e o defensor nao podem ser o mesmo territorio.\n");
            } else {
                Territorio* atacante = &mapa[idxAtacante];
                Territorio* defensor = &mapa[idxDefensor];

                if (strcmp(atacante->cor, defensor->cor) == 0) {
                    printf("Erro: nao e permitido atacar um territorio da mesma cor (mesmo dono).\n");
                } else if (atacante->tropas <= 0) {
                    printf("Erro: o territorio atacante nao possui tropas suficientes para atacar.\n");
                } else {
                    /* Executa o ataque (usando ponteiros) e exibe o resultado */
                    atacar(atacante, defensor);
                    printf("\nEstado dos territorios apos o ataque:\n");
                    exibirTerritorios(mapa, total);
                }
            }
        }

    } while (opcao != 0);

    /* Libera memoria antes de encerrar */
    liberarMemoria(mapa);
    printf("Memoria liberada. Programa finalizado.\n");

    return 0;
}

/* ---------- Implementacao das funcoes ---------- */

/* Aloca dinamicamente um vetor de Territorio com calloc */
Territorio* alocarMapa(int n) {
    Territorio* mapa = (Territorio*) calloc((size_t)n, sizeof(Territorio));
    return mapa;
}

/* Cadastro dos territorios (usa ponteiro para mapa) */
void cadastrarTerritorios(Territorio* mapa, int n) {
    printf("\n=== CADASTRO DOS TERRITORIOS ===\n");
    for (int i = 0; i < n; i++) {
        printf("\nTerritorio %d\n", i + 1);

        printf("Digite o nome do territorio: ");
        scanf(" %[^\n]", mapa[i].nome); // le linha ate newline (permite espacos)

        printf("Digite a cor do exercito (dono): ");
        scanf(" %[^\n]", mapa[i].cor);

        mapa[i].tropas = lerInteiro("Digite a quantidade de tropas (>= 0): ", 0, 1000000);
    }
}

/* Exibe todos os territorios (const pointer ja que nao modifica) */
void exibirTerritorios(const Territorio* mapa, int n) {
    printf("\n--- MAPA DE TERRITORIOS ---\n");
    for (int i = 0; i < n; i++) {
        printf("[%2d] Nome: %-25s | Cor: %-8s | Tropas: %d\n",
               i + 1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("---------------------------\n");
}

/*
    Funcao de ataque:
    - Recebe ponteiros para o atacante e defensor.
    - Cada lado rola um dado (1 a 6).
    - Se atacante vencer (valor maior), defensor muda de cor para a do atacante
      e recebe metade (arredondado para baixo) das tropas do atacante.
      O atacante perde essa quantidade transferida.
    - Se empate, consideramos empate -> atacante perde 1 tropa (simples regra).
    - Se atacante perder, atacante perde 1 tropa.
*/
void atacar(Territorio* atacante, Territorio* defensor) {
    printf("\n=== ATAQUE INICIADO ===\n");
    printf("Atacante: %s (Cor: %s, Tropas: %d)\n", atacante->nome, atacante->cor, atacante->tropas);
    printf("Defensor: %s (Cor: %s, Tropas: %d)\n", defensor->nome, defensor->cor, defensor->tropas);

    /* Simula a rolagem de dados: 1 a 6 para cada */
    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;

    printf("Rolagem -> Atacante: %d | Defensor: %d\n", dadoAtacante, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        /* Atacante vence: transfere cor e metade das tropas */
        int transferidas = atacante->tropas / 2; // metade (arredondando para baixo)
        if (transferidas < 1) {
            /* Se atacante tiver 1 tropa, consideramos captura com 1 tropa transferida */
            transferidas = (atacante->tropas > 0) ? 1 : 0;
        }

        /* Atualiza defensor via ponteiro */
        strcpy(defensor->cor, atacante->cor);       // defensor muda de dono
        strcpy(defensor->nome, atacante->nome);       // defensor muda de dono
        defensor->tropas = transferidas;           // defensor recebe tropas transferidas
        atacante->tropas -= transferidas;          // atacante perde as tropas transferidas

        printf("Resultado: Atacante VENCEU! %d tropas transferidas para o defensor.\n", transferidas);
    } else if (dadoAtacante < dadoDefensor) {
        /* Atacante perde: perde 1 tropa */
        atacante->tropas -= 1;
        if (atacante->tropas < 0) atacante->tropas = 0;
        printf("Resultado: Atacante PERDEU! Perdeu 1 tropa.\n");
    } else {
        /* Empate: regra simples -> atacante perde 1 tropa */
        atacante->tropas -= 1;
        if (atacante->tropas < 0) atacante->tropas = 0;
        printf("Resultado: EMPATE! Atacante perde 1 tropa por empate.\n");
    }

    printf("Estado apos o combate:\n");
    printf("Atacante: %s | Cor: %s | Tropas: %d\n", atacante->nome, atacante->cor, atacante->tropas);
    printf("Defensor: %s  | Cor: %s | Tropas: %d\n", defensor->nome, defensor->cor, defensor->tropas);
}

/* Libera a memoria alocada para o mapa */
void liberarMemoria(Territorio* mapa) {
    if (mapa != NULL) {
        free(mapa);
    }
}

/* Funcao utilitaria para ler um inteiro com validacao de faixa */
int lerInteiro(const char* mensagem, int min, int max) {
    int valor;
    int result;
    do {
        printf("%s", mensagem);
        result = scanf("%d", &valor);
        if (result != 1) {
            /* entrada invalida: limpa buffer e repete */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Entrada invalida. Digite um numero inteiro.\n");
            continue;
        }
        if (valor < min || valor > max) {
            printf("Valor fora da faixa permitida (%d a %d). Tente novamente.\n", min, max);
        } else {
            break;
        }
    } while (1);

    /* limpa o newline pendente no buffer para leituras de string posteriores */
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return valor;
}
