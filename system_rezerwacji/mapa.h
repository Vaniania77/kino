#ifndef MAPA_H
#define MAPA_H

#include "cennik.h"

#define WIERSZE 10
#define MIEJSCA 15

typedef struct
{
    int rzad;
    int miejsce;
} Miejsce;

void inicjalizujSale(int sala[WIERSZE][MIEJSCA]);
void wyswietlMape(int sala[WIERSZE][MIEJSCA]);
Miejsce losujMiejsce(int sala[WIERSZE][MIEJSCA], Strefa strefa);

#endif
