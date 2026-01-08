#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char marka[50];
    char model[50];
    int rocznik;
    float pojemnosc;
    char rodzaj_silnika[50];
} samochod;

typedef struct element
{
    struct element* poprzedni;
    samochod dane;
    struct element* nastepny;
} element;

void dodajNaKoniec(element** poczatek, element** koniec, samochod dostarczone_dane)
{
    element* nowy = (element*)malloc(sizeof(element));
    if (nowy == NULL)
    {
        printf("blad alokacji pamieci\n");
        return;
    }

    nowy->dane = dostarczone_dane;
    nowy->nastepny = NULL;
    nowy->poprzedni = *koniec;

    if (*koniec != NULL)
    {
        (*koniec)->nastepny = nowy;
    }
    else
    {
        *poczatek = nowy;
    }
    *koniec = nowy;
}

void wyswietlListe(element* poczatek)
{
    if (poczatek == NULL)
    {
        printf("lista jest pusta\n");
        return;
    }

    printf("\n%-20s %-20s %-20s %-20s %-20s\n", "Marka:", "Model:", "Rocznik:", "Pojemnosc:", "Silnik:""\n");

    element* pomocniczy = poczatek;
    while (pomocniczy != NULL)
    {
        printf("%-20s %-20s %-20d %-20.1f %-20s\n",
            pomocniczy->dane.marka,
            pomocniczy->dane.model,
            pomocniczy->dane.rocznik,
            pomocniczy->dane.pojemnosc,
            pomocniczy->dane.rodzaj_silnika
        );
        pomocniczy = pomocniczy->nastepny;
    }
    printf("\n");
}

void wyczyscListe(element** poczatek, element** koniec)
{
    element* pomocniczy = *poczatek;
    while (pomocniczy != NULL)
    {
        element* doUsuniecia = pomocniczy;
        pomocniczy = pomocniczy->nastepny;
        free(doUsuniecia);
    }
    *poczatek = NULL;
    *koniec = NULL;
    printf("wczyszczono liste.\n");
}

void wczytajZPliku(const char* nazwaPliku, element** poczatek, element** koniec)
{
    FILE* plik = fopen(nazwaPliku, "r");
    if (plik == NULL)
    {
        printf("nie mozna otworzyc pliku: %s\n", nazwaPliku);
        return;
    }

    char bufor[512];
    if (fgets(bufor, sizeof(bufor), plik) == NULL)
    {
        fclose(plik);
        return;
    }

    samochod temp;
    while (fscanf(plik, "%[^;];%[^;];%d;%f;%[^\n]\n",
        temp.marka,
        temp.model,
        &temp.rocznik,
        &temp.pojemnosc,
        temp.rodzaj_silnika) == 5)
    {
        dodajNaKoniec(poczatek, koniec, temp);
    }

    fclose(plik);
    printf("Dane wczytane z pliku '%s'\n", nazwaPliku);
}


void zamienAdresy(element* elem1, element* elem2, element** poczatek, element** koniec)
{
    element* przed_elem1 = elem1->poprzedni;
    element* po_elem2 = elem2->nastepny;

    if (przed_elem1 != NULL) 
    {
        przed_elem1->nastepny = elem2;
    }
    else 
    {
        *poczatek = elem2;
    }

    if (po_elem2 != NULL) 
    {
        po_elem2->poprzedni = elem1;
    }
    else 
    {
        *koniec = elem1;
    }

    elem2->poprzedni = przed_elem1;
    elem2->nastepny = elem1;
    elem1->poprzedni = elem2;
    elem1->nastepny = po_elem2;
}

void sortujListe(element** poczatek, element** koniec, int kryterium)
{
    if (*poczatek == NULL) 
    {
        return;
    }

    int zamiana;
    do
    {
        zamiana = 0;
        element* aktualny = *poczatek;

        while (aktualny->nastepny != NULL)
        {
            element* nastepny = aktualny->nastepny;
            int wynik = 0;

            if (kryterium == 1)     
            {
                wynik = strcmp(aktualny->dane.marka, nastepny->dane.marka);
            }
            else if (kryterium == 2) 
            {
                wynik = strcmp(aktualny->dane.model, nastepny->dane.model);
            }
            else if (kryterium == 3) 
            {
                wynik = strcmp(aktualny->dane.rodzaj_silnika, nastepny->dane.rodzaj_silnika);
            }

            if (wynik > 0)
            {
                zamienAdresy(aktualny, nastepny, poczatek, koniec);
                zamiana = 1;
            }
            else
            {
                aktualny = aktualny->nastepny;
            }
        }
    } while (zamiana);
    printf("lista zostala posortowana\n");
}

int main()
{
    element* poczatek = NULL;
    element* koniec = NULL;

    wczytajZPliku("samochody.csv", &poczatek, &koniec);
    wyswietlListe(poczatek);

    int wybor = 0;
    do
    {
        printf("\nMENU SORTOWANIA:\n");
        printf("1. Sortuj wg Marki\n");
        printf("2. Sortuj wg Modelu\n");
        printf("3. Sortuj wg Silnika\n");
        printf("0. Wyjscie\n");
        printf("Twoj wybor: ");
        scanf("%d", &wybor);

        switch (wybor)
        {
        case 1:
            sortujListe(&poczatek, &koniec, 1);
            wyswietlListe(poczatek);
            break;

        case 2:
            sortujListe(&poczatek, &koniec, 2);
            wyswietlListe(poczatek);
            break;

        case 3:
            sortujListe(&poczatek, &koniec, 3);
            wyswietlListe(poczatek);
            break;

        case 0:
            printf("konczenie programu\n");
            break;

        default:
            printf("niepoprawna opcja\n");
            break;
        }

    } while (wybor != 0);

    wyczyscListe(&poczatek, &koniec);

    return 0;
}
