#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FILEIRAS 3
#define POLTRONAS 4
#define MAX_CHANCES 3
#define PRECO 20.0

// STRUCT: a "ficha" de cada ingresso
typedef struct {
    char nome[30];
    int fileira;
    int poltrona;
    float valor;
    int ativo;   // 1 = valido, 0 = cancelado
} Ingresso;

// Le um numero e so aceita entre minimo e maximo
int lerOpcao(int minimo, int maximo) {
    int numero;
    while (scanf("%d", &numero) != 1 || numero < minimo || numero > maximo) {
        while (getchar() != '\n');   // limpa o que foi digitado errado
        printf("Opcao invalida. Digite de %d a %d: ", minimo, maximo);
    }
    return numero;
}

// MATRIZ: desenha a sala (0 = livre, 1 = ocupada)
void mostrarSala(int sala[FILEIRAS][POLTRONAS]) {
    int i, j;
    printf("\n======== TELA ========\n");
    printf("         1 2 3 4\n");
    for (i = 0; i < FILEIRAS; i++) {
        printf("Fileira %d ", i + 1);
        for (j = 0; j < POLTRONAS; j++) {
            printf("%d ", sala[i][j]);
        }
        printf("\n");
    }
    printf("0 = livre | 1 = ocupada\n");
}

// PASSAGEM POR VALOR: recebe uma COPIA do ingresso
void mostrarIngresso(Ingresso ing) {
    printf("--- INGRESSO ---\n");
    printf("%s | Fileira %d | Poltrona %d | R$ %.2f\n",
           ing.nome, ing.fileira, ing.poltrona, ing.valor);
}

// PASSAGEM POR ENDERECO: qtd, chances, total e premioSaiu
// sao ponteiros, entao a funcao muda as variaveis da main
void comprarIngresso(int sala[FILEIRAS][POLTRONAS], Ingresso ingressos[],
                     int *qtd, int *chances, float *total,
                     int premioFil, int premioPol, int *premioSaiu) {
    Ingresso novo;
    int estudante;

    if (*chances == 0) {
        printf("Suas chances acabaram!\n");
        return;
    }

    printf("Seu nome: ");
    scanf(" %29[^\n]", novo.nome);
    printf("E estudante? (1 = sim, 0 = nao): ");
    estudante = lerOpcao(0, 1);

    mostrarSala(sala);
    printf("Fileira (1 a 3): ");
    novo.fileira = lerOpcao(1, FILEIRAS);
    printf("Poltrona (1 a 4): ");
    novo.poltrona = lerOpcao(1, POLTRONAS);

    // Regra: nao vende poltrona ocupada (e nao gasta chance)
    if (sala[novo.fileira - 1][novo.poltrona - 1] == 1) {
        printf("Poltrona ocupada! Escolha outra.\n");
        return;
    }

    // Regra: estudante paga meia
    if (estudante == 1)
        novo.valor = PRECO / 2;
    else
        novo.valor = PRECO;
    novo.ativo = 1;

    sala[novo.fileira - 1][novo.poltrona - 1] = 1;  // ocupa a poltrona
    ingressos[*qtd] = novo;                          // guarda no vetor
    (*qtd)++;
    (*chances)--;
    *total = *total + novo.valor;

    mostrarIngresso(novo);

    // Confere se e a poltrona premiada
    if (*premioSaiu == 0 && novo.fileira - 1 == premioFil && novo.poltrona - 1 == premioPol) {
        printf("PARABENS! Voce ganhou a cesta de pipoca e snacks!\n");
        *premioSaiu = 1;
    } else if (*premioSaiu == 0) {
        printf("Nao foi dessa vez... Chances restantes: %d\n", *chances);
    }
}

// Cancela um ingresso: libera a poltrona e devolve o dinheiro
void cancelarIngresso(int sala[FILEIRAS][POLTRONAS], Ingresso ingressos[],
                      int qtd, float *total) {
    int fileira, poltrona, i;

    printf("Fileira (1 a 3): ");
    fileira = lerOpcao(1, FILEIRAS);
    printf("Poltrona (1 a 4): ");
    poltrona = lerOpcao(1, POLTRONAS);

    // Regra: nao cancela poltrona livre
    if (sala[fileira - 1][poltrona - 1] == 0) {
        printf("Essa poltrona esta livre. Nada para cancelar.\n");
        return;
    }

    for (i = 0; i < qtd; i++) {
        if (ingressos[i].ativo == 1 && ingressos[i].fileira == fileira &&
            ingressos[i].poltrona == poltrona) {
            ingressos[i].ativo = 0;
            sala[fileira - 1][poltrona - 1] = 0;
            *total = *total - ingressos[i].valor;
            printf("Ingresso cancelado. Devolvido: R$ %.2f\n", ingressos[i].valor);
            return;
        }
    }
}

// VETOR: percorre os ingressos e mostra os validos
void listarIngressos(Ingresso ingressos[], int qtd, float total, int premioSaiu) {
    int i;
    printf("\n--- INGRESSOS VENDIDOS ---\n");
    for (i = 0; i < qtd; i++) {
        if (ingressos[i].ativo == 1) {
            mostrarIngresso(ingressos[i]);
        }
    }
    printf("Total arrecadado: R$ %.2f\n", total);
    if (premioSaiu == 1)
        printf("A cesta de pipoca ja saiu!\n");
    else
        printf("A cesta de pipoca ainda nao saiu.\n");
}

int main(void) {
    int sala[FILEIRAS][POLTRONAS] = {{0}};   // MATRIZ: sala toda livre
    Ingresso ingressos[MAX_CHANCES];          // VETOR de structs
    int qtd = 0, chances = MAX_CHANCES, premioSaiu = 0, opcao;
    float total = 0;
    int premioFil, premioPol;

    // Sorteia escondido a poltrona premiada
    srand((unsigned)time(NULL));
    premioFil = rand() % FILEIRAS;    // 0 a 2
    premioPol = rand() % POLTRONAS;   // 0 a 3

    do {
        printf("\n===== CINE PIPOCA =====\n");
        printf("Chances: %d\n", chances);
        printf("1 - Ver sala\n");
        printf("2 - Comprar ingresso\n");
        printf("3 - Cancelar ingresso\n");
        printf("4 - Ver ingressos e total\n");
        printf("0 - Sair\nEscolha: ");
        opcao = lerOpcao(0, 4);

        switch (opcao) {
            case 1: mostrarSala(sala); break;
            case 2: comprarIngresso(sala, ingressos, &qtd, &chances, &total,
                                    premioFil, premioPol, &premioSaiu); break;
            case 3: cancelarIngresso(sala, ingressos, qtd, &total); break;
            case 4: listarIngressos(ingressos, qtd, total, premioSaiu); break;
            case 0: printf("Obrigada por vir ao Cine Pipoca!\n"); break;
        }
    } while (opcao != 0);

    return 0;
}