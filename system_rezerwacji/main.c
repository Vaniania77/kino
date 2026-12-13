#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bilet.h"
#include "mapa.h"

static int wczytajTekst(const char *komunikat, char *tekst, size_t rozmiar)
{
    for(;;)
    {
        char *koniec;
        int znak;

        printf("%s", komunikat);
        if(fgets(tekst, (int)rozmiar, stdin) == NULL)
        {
            return 0;
        }

        koniec = strchr(tekst, '\n');
        if(koniec != NULL)
        {
            *koniec = '\0';
        }
        else if(!feof(stdin))
        {
            while((znak = getchar()) != '\n' && znak != EOF)
            {
            }
            printf("Wpis jest za dlugi. Sprobuj ponownie.\n");
            continue;
        }

        if(tekst[0] == '\0')
        {
            printf("Wartosc nie moze byc pusta.\n");
            continue;
        }

        return 1;
    }
}

static int wczytajWybor(const char *komunikat, int minimum, int maksimum, int *wybor)
{
    char linia[64];

    for(;;)
    {
        char *koniec;
        long wartosc;
        int znak;

        printf("%s", komunikat);
        if(fgets(linia, sizeof(linia), stdin) == NULL)
        {
            return 0;
        }

        if(strchr(linia, '\n') == NULL && !feof(stdin))
        {
            while((znak = getchar()) != '\n' && znak != EOF)
            {
            }
            printf("Nieprawidlowy wybor. Sprobuj ponownie.\n");
            continue;
        }

        errno = 0;
        wartosc = strtol(linia, &koniec, 10);
        while(isspace((unsigned char)*koniec))
        {
            koniec++;
        }

        if(errno == ERANGE || koniec == linia || *koniec != '\0' ||
           wartosc < minimum || wartosc > maksimum)
        {
            printf("Wybierz liczbe od %d do %d.\n", minimum, maksimum);
            continue;
        }

        *wybor = (int)wartosc;
        return 1;
    }
}

static int wyswietlRepertuar(void)
{
    FILE *plik = fopen("repertuar.txt", "r");
    int znak;
    int pusty = 1;
    int ostatniZnak = '\n';

    if(plik == NULL)
    {
        perror("Nie mozna otworzyc repertuar.txt");
        return 0;
    }

    printf("\n===== REPERTUAR =====\n");
    while((znak = fgetc(plik)) != EOF)
    {
        putchar(znak);
        if(!isspace((unsigned char)znak))
        {
            pusty = 0;
        }
        ostatniZnak = znak;
    }

    if(ferror(plik))
    {
        fprintf(stderr, "Blad odczytu repertuar.txt\n");
        fclose(plik);
        return 0;
    }

    if(fclose(plik) != 0)
    {
        perror("Blad zamkniecia repertuar.txt");
        return 0;
    }

    if(pusty)
    {
        printf("Repertuar jest pusty. Wprowadz dane seansu recznie.\n");
    }
    else if(ostatniZnak != '\n')
    {
        putchar('\n');
    }
    printf("=====================\n");
    return 1;
}

static int wczytajZajeteMiejsca(int sala[WIERSZE][MIEJSCA])
{
    FILE *plik = fopen("bilet.txt", "r");
    char linia[256];
    int numerSali = 0;
    int rzad = 0;
    int miejsce = 0;

    if(plik == NULL)
    {
        if(errno == ENOENT)
        {
            return 1;
        }
        perror("Nie mozna odczytac bilet.txt");
        return 0;
    }

    while(fgets(linia, sizeof(linia), plik) != NULL)
    {
        int wartosc;

        if(sscanf(linia, "Sala: %d", &wartosc) == 1)
        {
            numerSali = wartosc;
        }
        else if(sscanf(linia, "Rzad: %d", &wartosc) == 1)
        {
            rzad = wartosc;
        }
        else if(sscanf(linia, "Miejsce: %d", &wartosc) == 1)
        {
            miejsce = wartosc;
            if(numerSali == 1 && rzad >= 1 && rzad <= WIERSZE &&
               miejsce >= 1 && miejsce <= MIEJSCA)
            {
                sala[rzad - 1][miejsce - 1] = 1;
            }
        }
    }

    if(ferror(plik))
    {
        fprintf(stderr, "Blad odczytu bilet.txt\n");
        fclose(plik);
        return 0;
    }

    if(fclose(plik) != 0)
    {
        perror("Blad zamkniecia bilet.txt");
        return 0;
    }

    return 1;
}

static int wyswietlBilety(void)
{
    FILE *plik = fopen("bilet.txt", "r");
    int znak;

    if(plik == NULL)
    {
        perror("Nie mozna otworzyc bilet.txt do odczytu");
        return 0;
    }

    printf("\n===== ZAPISANE BILETY =====\n");
    while((znak = fgetc(plik)) != EOF)
    {
        putchar(znak);
    }

    if(ferror(plik))
    {
        fprintf(stderr, "Blad odczytu bilet.txt\n");
        fclose(plik);
        return 0;
    }

    if(fclose(plik) != 0)
    {
        perror("Blad zamkniecia bilet.txt");
        return 0;
    }

    printf("===========================\n");
    return 1;
}

int main(void)
{
    char film[100];
    char data[20];
    char godzina[10];
    int typWyboru;
    int strefaWyboru;
    TypBiletu typ;
    Strefa strefa;
    int sala[WIERSZE][MIEJSCA];
    Miejsce miejsce;

    wyswietlCennik();
    if(!wyswietlRepertuar())
    {
        return EXIT_FAILURE;
    }

    if(!wczytajTekst("Podaj tytul filmu: ", film, sizeof(film)) ||
       !wczytajTekst("Podaj date seansu (RRRR-MM-DD): ", data, sizeof(data)) ||
       !wczytajTekst("Podaj godzine seansu (GG:MM): ", godzina, sizeof(godzina)))
    {
        fprintf(stderr, "Nie udalo sie odczytac danych seansu.\n");
        return EXIT_FAILURE;
    }

    printf("\nTyp biletu:\n1. Normalny\n2. Ulgowy\n");
    if(!wczytajWybor("Wybor: ", 1, 2, &typWyboru))
    {
        fprintf(stderr, "Nie udalo sie odczytac typu biletu.\n");
        return EXIT_FAILURE;
    }
    typ = typWyboru == 1 ? NORMALNY : ULGOWY;

    printf("\nWybierz strefe:\n1. Basic\n2. Regular\n3. Premium\n");
    if(!wczytajWybor("Wybor: ", 1, 3, &strefaWyboru))
    {
        fprintf(stderr, "Nie udalo sie odczytac strefy.\n");
        return EXIT_FAILURE;
    }
    switch(strefaWyboru)
    {
        case 1:
            strefa = BASIC;
            break;
        case 2:
            strefa = REGULAR;
            break;
        default:
            strefa = PREMIUM;
            break;
    }

    inicjalizujSale(sala);
    if(!wczytajZajeteMiejsca(sala))
    {
        return EXIT_FAILURE;
    }

    printf("\nMapa sali 1 przed przydzialem:\n");
    wyswietlMape(sala);
    miejsce = losujMiejsce(sala, strefa);
    if(miejsce.rzad == 0 || miejsce.miejsce == 0)
    {
        printf("Brak wolnych miejsc w wybranej strefie.\n");
        return EXIT_FAILURE;
    }

    printf("Przydzielono: rzad %d, miejsce %d.\n", miejsce.rzad, miejsce.miejsce);
    wyswietlMape(sala);

    if(!zapiszBilet(
        film,
        data,
        godzina,
        1,
        miejsce.rzad,
        miejsce.miejsce,
        strefa,
        typ))
    {
        return EXIT_FAILURE;
    }

    if(!wyswietlBilety())
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}