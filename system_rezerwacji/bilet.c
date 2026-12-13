#include <stdio.h>
#include "bilet.h"

const char* nazwaStrefy(Strefa strefa)
{
    switch(strefa)
    {
        case BASIC: return "Basic";
        case REGULAR: return "Regular";
        case PREMIUM: return "Premium";
        default: return "Nieznana";
    }
}

const char* nazwaTypu(TypBiletu typ)
{
    switch(typ)
    {
        case NORMALNY: return "Normalny";
        case ULGOWY: return "Ulgowy";
        default: return "Nieznany";
    }
}

int zapiszBilet(
    char film[],
    char data[],
    char godzina[],
    int sala,
    int rzad,
    int miejsce,
    Strefa strefa,
    TypBiletu typ)
{
    float cena = obliczCene(strefa, typ);
    FILE *plik = fopen("bilet.txt", "a");
    int bladZapisu;

    if(plik == NULL)
    {
        perror("Nie mozna otworzyc bilet.txt");
        return 0;
    }

    fprintf(plik, "\n====================================\n");
    fprintf(plik, "            BILET KINO\n");
    fprintf(plik, "====================================\n");
    fprintf(plik, "Film: %s\n", film);
    fprintf(plik, "Data: %s\n", data);
    fprintf(plik, "Godzina: %s\n", godzina);
    fprintf(plik, "Sala: %d\n", sala);
    fprintf(plik, "Rzad: %d\n", rzad);
    fprintf(plik, "Miejsce: %d\n", miejsce);

    fprintf(
        plik,
        "Typ biletu: %s %s\n",
        nazwaTypu(typ),
        nazwaStrefy(strefa)
    );

    fprintf(plik, "Cena: %.2f zl\n", cena);
    fprintf(plik, "====================================\n");

    bladZapisu = ferror(plik);
    if(fclose(plik) != 0)
    {
        bladZapisu = 1;
    }

    if(bladZapisu)
    {
        fprintf(stderr, "Blad zapisu biletu do bilet.txt\n");
        return 0;
    }

    return 1;
}