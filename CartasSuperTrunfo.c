/* supertrunfo_real.c
   Desafio final - comparação de cartas (2 atributos)
   Dados reais (2025) — fontes listadas abaixo.
   Compilar: gcc supertrunfo_real.c -o supertrunfo.exe
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char nome[50];
    double populacao_milhoes; /* em milhões de habitantes */
    double area_km2;
    double pib_trilhoes_usd;  /* em trilhões USD */
    double densidade;         /* hab / km2 (calculada) */
} Carta;

/* Função para limpar buffer stdin quando entrada inválida */
void limpa_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* Mostra menu do atributo (dinâmico) */
void mostra_menu_excluindo(int exclui) {
    if (exclui != 1) printf("1 - População (milhões)\n");
    if (exclui != 2) printf("2 - Área (km²)\n");
    if (exclui != 3) printf("3 - PIB (trilhões US$)\n");
    if (exclui != 4) printf("4 - Densidade Demográfica (hab/km²)\n");
}

/* Retorna valor do atributo pela opção (1..4) para uma carta */
double pega_valor_por_atributo(const Carta *c, int atributo) {
    switch (atributo) {
        case 1: return c->populacao_milhoes;    /* em milhões */
        case 2: return c->area_km2;             /* km2 */
        case 3: return c->pib_trilhoes_usd;     /* trilhões USD */
        case 4: return c->densidade;            /* hab/km2 */
        default: return 0.0;
    }
}

/* Nome do atributo para exibição */
const char* nome_atributo(int attr) {
    switch (attr) {
        case 1: return "Populacao (milhoes)";
        case 2: return "Area (km2)";
        case 3: return "PIB (tri US$)";
        case 4: return "Densidade (hab/km2)";
        default: return "Atributo invalido";
    }
}

int main() {
    /* --- Cartas com dados reais 2025 (fontes abaixo) --- */
    /* Valores:
         populacao_milhoes: em milhões (ex: 213.362 -> 213,362,000 pessoas)
         area_km2: km2
         pib_trilhoes_usd: trilhoes USD (ex: 30.62 -> 30.62 trilhoes)
    */
    Carta carta1 = {"Brasil", 213.362, 8515770.0, 2.26, 0.0};  /* fontes: IMF, CIA/World Bank, IMF */
    Carta carta2 = {"Estados Unidos", 347.276, 9833520.0, 30.62, 0.0}; /* fontes: UN/Worldometer, Wikipedia, IMF */
    Carta carta3 = {"China", 1416.096, 9596961.0, 19.40, 0.0}; /* fontes: Worldometer/UN, UN, IMF */
    Carta carta4 = {"India", 1463.866, 3287263.0, 4.13, 0.0}; /* fontes: IMF/UN, UN, IMF */
    Carta carta5 = {"Japao", 123.103, 377975.0, 4.28, 0.0}; /* fontes: Worldometer/UN, Britannica, IMF */
    Carta carta6 = {"Alemanha", 84.100, 357022.0, 4.74, 0.0}; /* fontes: UN/World Bank, CIA/Wikipedia, IMF */

    /* Calcula densidades (hab/km2) = (populacao_milhoes * 1e6) / area */
    Carta cartas[6] = {carta1, carta2, carta3, carta4, carta5, carta6};
    for (int i = 0; i < 6; ++i) {
        cartas[i].densidade = (cartas[i].populacao_milhoes * 1e6) / cartas[i].area_km2;
    }

    /* Escolha das duas cartas a comparar (menu simples) */
    int idx1 = -1, idx2 = -1;
    printf("=== SUPER TRUNFO (2 atributos) - VERSAO COM DADOS REAIS 2025 ===\n\n");
    printf("Cartas disponiveis:\n");
    for (int i = 0; i < 6; ++i) {
        printf("%d - %s\n", i+1, cartas[i].nome);
    }

    printf("\nEscolha a primeira carta (1-6): ");
    if (scanf("%d", &idx1) != 1 || idx1 < 1 || idx1 > 6) {
        printf("Entrada invalida. Encerrando.\n");
        return 1;
    }
    limpa_buffer();

    printf("Escolha a segunda carta (1-6) (diferente da primeira): ");
    if (scanf("%d", &idx2) != 1 || idx2 < 1 || idx2 > 6 || idx2 == idx1) {
        printf("Entrada invalida (nao pode ser igual ou fora do intervalo). Encerrando.\n");
        return 1;
    }
    limpa_buffer();

    /* Ajusta indices para 0-based */
    idx1 -= 1;
    idx2 -= 1;

    /* Menu dinamico para escolha dos atributos */
    int escolhaA = 0, escolhaB = 0;
    printf("\nEscolha o PRIMEIRO atributo para comparar (digite o numero):\n");
    mostra_menu_excluindo(0);
    printf("Sua escolha: ");
    if (scanf("%d", &escolhaA) != 1 || escolhaA < 1 || escolhaA > 4) {
        printf("Opcao invalida. Encerrando.\n");
        return 1;
    }
    limpa_buffer();

    /* Segundo atributo — menu dinamico que omite o primeiro escolhido */
    printf("\nEscolha o SEGUNDO atributo (diferente do primeiro):\n");
    mostra_menu_excluindo(escolhaA);
    printf("Sua escolha: ");
    if (scanf("%d", &escolhaB) != 1 || escolhaB < 1 || escolhaB > 4 || escolhaB == escolhaA) {
        printf("Opcao invalida (deve ser diferente do primeiro). Encerrando.\n");
        return 1;
    }
    limpa_buffer();

    /* Pega os valores correspondentes para cada carta */
    double v1_attr1 = pega_valor_por_atributo(&cartas[idx1], escolhaA);
    double v2_attr1 = pega_valor_por_atributo(&cartas[idx2], escolhaA);
    double v1_attr2 = pega_valor_por_atributo(&cartas[idx1], escolhaB);
    double v2_attr2 = pega_valor_por_atributo(&cartas[idx2], escolhaB);

    /* Comparações individuais (pontos) - regra: maior vence, EXCETO densidade (atributo 4) menor vence */
    int pontos1 = 0, pontos2 = 0;
    /* Atributo 1 */
    if (escolhaA == 4) {
        /* menor vence */
        (v1_attr1 < v2_attr1) ? pontos1++ : (v1_attr1 > v2_attr1 ? pontos2++ : (void)0);
    } else {
        (v1_attr1 > v2_attr1) ? pontos1++ : (v1_attr1 < v2_attr1 ? pontos2++ : (void)0);
    }

    /* Atributo 2 */
    if (escolhaB == 4) {
        (v1_attr2 < v2_attr2) ? pontos1++ : (v1_attr2 > v2_attr2 ? pontos2++ : (void)0);
    } else {
        (v1_attr2 > v2_attr2) ? pontos1++ : (v1_attr2 < v2_attr2 ? pontos2++ : (void)0);
    }

    /* Soma dos atributos (usando os mesmos valores numéricos)
       Observação: População está em milhões — soma será coerente para comparação relativa. */
    double soma1 = v1_attr1 + v1_attr2;
    double soma2 = v2_attr1 + v2_attr2;

    /* Exibição clara do resultado */
    printf("\n=== RESULTADO ===\n");
    printf("%s  vs  %s\n\n", cartas[idx1].nome, cartas[idx2].nome);
    printf("Atributos usados: 1) %s   2) %s\n\n", nome_atributo(escolhaA), nome_atributo(escolhaB));

    /* Mostra valores por carta, com formatação */
    printf("%-15s | %-18s | %-18s\n", "Pais", nome_atributo(escolhaA), nome_atributo(escolhaB));
    printf("-----------------------------------------------------------------\n");
    /* Para densidade (atributo 4) mostramos com 2 casas e unidades hab/km2,
       para populacao mostramos em milhões, area em km2, pib em trilhoes USD */
    if (escolhaA == 1) { /* populacao no col A */
        if (escolhaB == 4) {
            printf("%-15s | %9.3f (milhões)   | %9.2f (hab/km2)\n", cartas[idx1].nome, v1_attr1, v1_attr2);
            printf("%-15s | %9.3f (milhões)   | %9.2f (hab/km2)\n", cartas[idx2].nome, v2_attr1, v2_attr2);
        } else if (escolhaB == 2) {
            printf("%-15s | %9.3f (milhões)   | %9.0f (km2)\n", cartas[idx1].nome, v1_attr1, v1_attr2);
            printf("%-15s | %9.3f (milhões)   | %9.0f (km2)\n", cartas[idx2].nome, v2_attr1, v2_attr2);
        } else if (escolhaB == 3) {
            printf("%-15s | %9.3f (milhoes)   | %9.2f (tri USD)\n", cartas[idx1].nome, v1_attr1, v1_attr2);
            printf("%-15s | %9.3f (milhoes)   | %9.2f (tri USD)\n", cartas[idx2].nome, v2_attr1, v2_attr2);
        } else { /* B == 1 nao acontece (proibido) */
            /* fallback */
            printf("%-15s | %9.3f | %9.3f\n", cartas[idx1].nome, v1_attr1, v1_attr2);
            printf("%-15s | %9.3f | %9.3f\n", cartas[idx2].nome, v2_attr1, v2_attr2);
        }
    } else {
        /* Caso geral: imprime com heurística - densidade com 2 casas, PIB 2 casas, area sem casas, populacao 3 casas */
        double a1_1 = v1_attr1, a1_2 = v1_attr2, a2_1 = v2_attr1, a2_2 = v2_attr2;
        /* Linha carta1 */
        printf("%-15s | ", cartas[idx1].nome);
        if (escolhaA == 4) printf("%9.2f (hab/km2)   | ", a1_1);
        else if (escolhaA == 3) printf("%9.2f (tri USD)   | ", a1_1);
        else if (escolhaA == 2) printf("%9.0f (km2)       | ", a1_1);
        else printf("%9.3f (milhoes)   | ", a1_1);

        if (escolhaB == 4) printf("%9.2f (hab/km2)\n", a1_2);
        else if (escolhaB == 3) printf("%9.2f (tri USD)\n", a1_2);
        else if (escolhaB == 2) printf("%9.0f (km2)\n", a1_2);
        else printf("%9.3f (milhoes)\n", a1_2);

        /* Linha carta2 */
        printf("%-15s | ", cartas[idx2].nome);
        if (escolhaA == 4) printf("%9.2f (hab/km2)   | ", a2_1);
        else if (escolhaA == 3) printf("%9.2f (tri USD)   | ", a2_1);
        else if (escolhaA == 2) printf("%9.0f (km2)       | ", a2_1);
        else printf("%9.3f (milhoes)   | ", a2_1);

        if (escolhaB == 4) printf("%9.2f (hab/km2)\n", a2_2);
        else if (escolhaB == 3) printf("%9.2f (tri USD)\n", a2_2);
        else if (escolhaB == 2) printf("%9.0f (km2)\n", a2_2);
        else printf("%9.3f (milhoes)\n", a2_2);
    }

    printf("\nSoma dos atributos (para desempate):\n