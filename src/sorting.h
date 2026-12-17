#ifndef SORTING_H
#define SORTING_H

#include "shipment.h"

enum KriteriaSort {
    SORT_BY_PRIORITAS = 1,
    SORT_BY_BERAT = 2,
    SORT_BY_ID = 3
};

void mergeSortPaket(Shipment data[], int jumlah, KriteriaSort kriteria, bool descending = true);
void insertionSortPaket(Shipment data[], int jumlah, KriteriaSort kriteria, bool descending = true);

#endif
