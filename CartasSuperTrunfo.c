#include <stdio.h>

int main() {
    // Carta 1 - Amazonas
    char estado1 = 'A'; // Representa Amazonas
    char codigo1[] = "AM01";
    char nomeCidade1[] = "Manaus";
    int populacao1 = 3941613;
    float area1 = 1570745.7;
    float pib1 = 131.531; // em bilhões de reais
    int pontosTuristicos1 = 20;

    // Carta 2 - Pará
    char estado2 = 'B'; // Representa Pará
    char codigo2[] = "PA02";
    char nomeCidade2[] = "Belem";
    int populacao2 = 8600000;
    float area2 = 1247955.0;
    float pib2 = 0; // não informado (pode atualizar depois)
    int pontosTuristicos2 = 30;

    // Exibindo as cartas
    printf("Carta 1:\n");
    printf("Estado: %c\n", estado1);
    printf("Código: %s\n", codigo1);
    printf("Nome da Cidade: %s\n", nomeCidade1);
    printf("População: %d\n", populacao1);
    printf("Área: %.2f km²\n", area1);
    printf("PIB: %.3f bilhões de reais\n", pib1);
    printf("Número de Pontos Turísticos: %d\n", pontosTuristicos1);

    printf("\nCarta 2:\n");
    printf("Estado: %c\n", estado2);
    printf("Código: %s\n", codigo2);
    printf("Nome da Cidade: %s\n", nomeCidade2);
    printf("População: %d\n", populacao2);
    printf("Área: %.2f km²\n", area2);
    printf("PIB: %.3f bilhões de reais\n", pib2);
    printf("Número de Pontos Turísticos: %d\n", pontosTuristicos2);

    return 0;
}