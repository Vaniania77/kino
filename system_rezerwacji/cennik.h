#ifndef CENNIK_H
#define CENNIK_H

typedef enum
{
    BASIC,
    REGULAR,
    PREMIUM
} Strefa;

typedef enum
{
    NORMALNY,
    ULGOWY
} TypBiletu;

float pobierzCeneBazowa(Strefa strefa);
float obliczCene(Strefa strefa, TypBiletu typ);
void wyswietlCennik(void);

#endif
