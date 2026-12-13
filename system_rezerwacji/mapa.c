#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "mapa.h"

#define RESET "\033[0m"
#define SZARY "\033[90m"
#define ZOLTY "\033[33m"
#define NIEBIESKI "\033[34m"
#define FIOLETOWY "\033[35m"

void inicjalizujSale(int sala[WIERSZE][MIEJSCA])
{
    int i,j;

    for(i=0;i<WIERSZE;i++)
    {
        for(j=0;j<MIEJSCA;j++)
        {
            sala[i][j] = 0;
        }
    }
}

void wyswietlMape(int sala[WIERSZE][MIEJSCA])
{
    int i,j;

    printf("\n");
    printf("============================================\n");
    printf("                 EKRAN\n");
    printf("============================================\n\n");

    for(i=0;i<WIERSZE;i++)
    {
        printf("R%02d ", i + 1);

        for(j=0;j<MIEJSCA;j++)
        {
            if(sala[i][j] == 1)
            {
                printf(SZARY "[XX]" RESET);
            }
            else
            {
                if(i < 3)
                {
                    printf(ZOLTY "[%02d]" RESET, j + 1);
                }
                else if(i < 7)
                {
                    printf(NIEBIESKI "[%02d]" RESET, j + 1);
                }
                else
                {
                    printf(FIOLETOWY "[%02d]" RESET, j + 1);
                }
            }
        }

        printf("\n");
    }

    printf("\n");
    printf(FIOLETOWY "[##]" RESET " Premium\n");
    printf(NIEBIESKI "[##]" RESET " Regular\n");
    printf(ZOLTY "[##]" RESET " Basic\n");
    printf(SZARY "[XX]" RESET " Zajete\n\n");
}

Miejsce losujMiejsce(int sala[WIERSZE][MIEJSCA], Strefa strefa)
{
    Miejsce m;
    int pierwszyRzad;
    int ostatniRzad;
    int wolne = 0;
    int wybor;
    int i, j;
    unsigned int zakres;
    unsigned int limit;
    unsigned int los;
    static int generatorZainicjalizowany = 0;

    switch(strefa)
    {
        case PREMIUM:
            pierwszyRzad = 7;
            ostatniRzad = WIERSZE;
            break;
        case REGULAR:
            pierwszyRzad = 3;
            ostatniRzad = 7;
            break;
        case BASIC:
            pierwszyRzad = 0;
            ostatniRzad = 3;
            break;
        default:
            m.rzad = 0;
            m.miejsce = 0;
            return m;
    }

    if(!generatorZainicjalizowany)
    {
        srand((unsigned int)time(NULL));
        generatorZainicjalizowany = 1;
    }

    for(i = pierwszyRzad; i < ostatniRzad; i++)
    {
        for(j = 0; j < MIEJSCA; j++)
        {
            if(sala[i][j] == 0)
            {
                wolne++;
            }
        }
    }

    if(wolne == 0)
    {
        m.rzad = 0;
        m.miejsce = 0;
        return m;
    }

    zakres = (unsigned int)RAND_MAX + 1U;
    limit = zakres - zakres % (unsigned int)wolne;
    do
    {
        los = (unsigned int)rand();
    }
    while(los >= limit);
    wybor = (int)(los % (unsigned int)wolne);

    for(i = pierwszyRzad; i < ostatniRzad; i++)
    {
        for(j = 0; j < MIEJSCA; j++)
        {
            if(sala[i][j] == 0)
            {
                if(wybor == 0)
                {
                    sala[i][j] = 1;
                    m.rzad = i + 1;
                    m.miejsce = j + 1;
                    return m;
                }

                wybor--;
            }
        }
    }

    m.rzad = 0;
    m.miejsce = 0;
    return m;
}