#include <stdio.h>
#include <stdlib.h>

typedef struct element
{
    struct element* p;
    int dane;
    struct element* n;
} element;

void dodajNaKoniec(element** poczatek,element** koniec, int dostarczone_dane) 
{
    element* nowy = malloc(sizeof(element));

    nowy->dane = dostarczone_dane;
    nowy->p = *koniec;
    nowy->n = NULL;

    if (*koniec != NULL) 
    {
        (*koniec)->n = nowy;
    }
    else 
    {
        *poczatek = nowy;
    }
    *koniec = nowy;
}

void wyswietlListe(element* poczatek)
{
    element* pomocniczy = poczatek; 
    while (pomocniczy != NULL) 
    {  
        printf("%d ", pomocniczy->dane);
        pomocniczy = pomocniczy->n; 
    }
    printf("\n");
}
int main() 
{
    element* poczatek = NULL;
    element* koniec = NULL;

    dodajNaKoniec(&poczatek, &koniec, 100);
    dodajNaKoniec(&poczatek, &koniec, 200);
    dodajNaKoniec(&poczatek, &koniec, 300);
    dodajNaKoniec(&poczatek, &koniec, 400);

    printf("zawartosc listy: ");
    wyswietlListe(poczatek);

    return 0;
}
