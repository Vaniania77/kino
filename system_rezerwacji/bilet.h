#ifndef BILET_H
#define BILET_H

#include "cennik.h"

int zapiszBilet(
    char film[],
    char data[],
    char godzina[],
    int sala,
    int rzad,
    int miejsce,
    Strefa strefa,
    TypBiletu typ);

#endif
