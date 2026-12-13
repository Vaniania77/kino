#include <stdio.h>
#include "cennik.h"

float pobierzCeneBazowa(Strefa strefa)
{
    switch(strefa)
    {
        case BASIC:
            return 20.0;

        case REGULAR:
            return 25.0;

        case PREMIUM:
            return 35.0;

        default:
            return 0.0;
    }
}

float obliczCene(Strefa strefa, TypBiletu typ)
{
    float cena = pobierzCeneBazowa(strefa);

    if(typ == NORMALNY)
    {
        return cena;
    }

    if(typ == ULGOWY)
    {
        return cena * 0.5f;
    }

    return 0.0f;
}

void wyswietlCennik(void)
{
    printf("\n===== CENNIK =====\n");
    printf("Basic   : 20.00 zl\n");
    printf("Regular : 25.00 zl\n");
    printf("Premium : 35.00 zl\n");
    printf("Ulgowy  : 50%% ceny\n");
    printf("==================\n");
}