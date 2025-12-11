#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> 

struct ObrazPGM
{
	int szerokosc;
	int wysokosc;
	int max_szarosc;
	char nazwa_obrazu[100];
	int** piksele;
};

int lepszyScanfDoInta()
{
	int liczba;
	while (scanf("%d", &liczba) != 1)
	{
		printf("Blad! To nie liczba. Sprobuj ponownie: ");
		while (getchar() != '\n');
	}
	return liczba;
}

void zwolnij_pamiec(struct ObrazPGM* obraz)
{
	if (obraz != NULL && obraz->piksele != NULL)
	{
		for (int i = 0; i < obraz->wysokosc; i++)
		{
			if (obraz->piksele[i] != NULL) free(obraz->piksele[i]);
		}
		free(obraz->piksele);
		obraz->piksele = NULL;
	}
}

int komentarze(FILE* plik)
{
	int liczba;
	int c;
	while (fscanf(plik, "%d", &liczba) != 1)
	{
		c = fgetc(plik);
		if (c == '#')
		{
			while ((c = fgetc(plik)) != '\n' && c != EOF);
		}
	}
	return liczba;
}

void odczytaj_obraz_pgm(const char* nazwa_pliku, struct ObrazPGM* obraz)
{
	FILE* plik = fopen(nazwa_pliku, "r");
	if (plik == NULL)
	{
		printf("Nie mozna otworzyc pliku '%s'\n", nazwa_pliku);
		obraz->piksele = NULL;
		return;
	}

	zwolnij_pamiec(obraz);

	char P2[3];
	fscanf(plik, "%2s", P2);
	if (strcmp(P2, "P2") != 0)
	{
		printf("Niepoprawny format pliku\n");
		fclose(plik);
		return;
	}

	obraz->szerokosc = komentarze(plik);
	obraz->wysokosc = komentarze(plik);
	obraz->max_szarosc = komentarze(plik);

	obraz->piksele = malloc(obraz->wysokosc * sizeof(int*));
	if (obraz->piksele == NULL)
	{
		fclose(plik);
		return;
	}

	for (int i = 0; i < obraz->wysokosc; i++)
	{
		obraz->piksele[i] = malloc(obraz->szerokosc * sizeof(int));
		if (obraz->piksele[i] == NULL)
		{
			obraz->wysokosc = i;
			zwolnij_pamiec(obraz);
			fclose(plik);
			return;
		}
	}

	for (int i = 0; i < obraz->wysokosc; i++)
	{
		for (int j = 0; j < obraz->szerokosc; j++)
		{
			obraz->piksele[i][j] = komentarze(plik);
		}
	}

	strcpy(obraz->nazwa_obrazu, nazwa_pliku);
	fclose(plik);
	printf("Wczytano obraz '%s' [%d x %d]\n", nazwa_pliku, obraz->szerokosc, obraz->wysokosc);
}

void zapisz_obraz_pgm(const char* nazwa_pliku, const struct ObrazPGM* obraz)
{
	if (obraz->piksele == NULL)
	{
		printf("Brak obrazu\n");
		return;
	}

	FILE* plik = fopen(nazwa_pliku, "w");
	if (plik == NULL)
	{
		printf("Blad zapisu '%s'\n", nazwa_pliku);
		return;
	}

	fprintf(plik, "P2\n%d %d\n%d\n", obraz->szerokosc, obraz->wysokosc, obraz->max_szarosc);

	for (int i = 0; i < obraz->wysokosc; i++)
	{
		for (int j = 0; j < obraz->szerokosc; j++)
		{
			fprintf(plik, "%d ", obraz->piksele[i][j]);
		}
		fprintf(plik, "\n");
	}
	fclose(plik);
	printf("Zapisano obraz do pliku '%s'\n", nazwa_pliku);
}

void negatyw(struct ObrazPGM* obraz)
{
	if (obraz == NULL || obraz->piksele == NULL) return;
	for (int i = 0; i < obraz->wysokosc; i++)
	{
		for (int j = 0; j < obraz->szerokosc; j++)
		{
			obraz->piksele[i][j] = obraz->max_szarosc - obraz->piksele[i][j];
		}
	}
	printf("Wykonano negatyw\n");
}

void odbicie_lustrzane(struct ObrazPGM* obraz, int tryb)
{
	if (obraz == NULL || obraz->piksele == NULL) return;

	if (tryb == 1)
	{
		for (int i = 0; i < obraz->wysokosc; i++)
		{
			for (int j = 0; j < obraz->szerokosc / 2; j++)
			{
				int temp = obraz->piksele[i][j];
				obraz->piksele[i][j] = obraz->piksele[i][obraz->szerokosc - 1 - j];
				obraz->piksele[i][obraz->szerokosc - 1 - j] = temp;
			}
		}
		printf("Wykonano odbicie poziome\n");
	}
	else if (tryb == 2)
	{
		for (int i = 0; i < obraz->wysokosc / 2; i++)
		{
			int* temp = obraz->piksele[i];
			obraz->piksele[i] = obraz->piksele[obraz->wysokosc - 1 - i];
			obraz->piksele[obraz->wysokosc - 1 - i] = temp;
		}
		printf("Wykonano odbicie pionowe\n");
	}
}

void obrot_90(struct ObrazPGM* obraz)
{
	if (obraz == NULL || obraz->piksele == NULL) return;

	int nowa_szer = obraz->wysokosc;
	int nowa_wys = obraz->szerokosc;

	int** nowe = malloc(nowa_wys * sizeof(int*));
	if (nowe == NULL) return;

	for (int i = 0; i < nowa_wys; i++)
	{
		nowe[i] = malloc(nowa_szer * sizeof(int));
		if (nowe[i] == NULL) return;
	}

	for (int i = 0; i < obraz->wysokosc; i++)
	{
		for (int j = 0; j < obraz->szerokosc; j++)
		{
			nowe[j][obraz->wysokosc - 1 - i] = obraz->piksele[i][j];
		}
	}
	zwolnij_pamiec(obraz);
	obraz->piksele = nowe;
	obraz->szerokosc = nowa_szer;
	obraz->wysokosc = nowa_wys;
}

void filtr_gaussa(struct ObrazPGM* obraz)
{
	if (obraz == NULL || obraz->piksele == NULL) return;

	int wagi[3][3] = { {1, 2, 1}, {2, 4, 2}, {1, 2, 1} };
	int suma_wag = 16;

	int** kopia = malloc(obraz->wysokosc * sizeof(int*));
	if (kopia == NULL) return;

	for (int i = 0; i < obraz->wysokosc; i++)
	{
		kopia[i] = malloc(obraz->szerokosc * sizeof(int));
		if (kopia[i] == NULL) return;
	}

	for (int i = 1; i < obraz->wysokosc - 1; i++)
	{
		for (int j = 1; j < obraz->szerokosc - 1; j++)
		{
			int nowa_wartosc = 0;
			for (int y = -1; y <= 1; y++)
			{
				for (int x = -1; x <= 1; x++)
				{
					nowa_wartosc += obraz->piksele[i + y][j + x] * wagi[y + 1][x + 1];
				}
			}
			kopia[i][j] = nowa_wartosc / suma_wag;
		}
	}

	for (int i = 0; i < obraz->wysokosc; i++)
	{
		for (int j = 0; j < obraz->szerokosc; j++)
		{
			if (!(i == 0 || i == obraz->wysokosc - 1 || j == 0 || j == obraz->szerokosc - 1))
			{
				obraz->piksele[i][j] = kopia[i][j];
			}
		}
		free(kopia[i]);
	}
	free(kopia);
	printf("Zastosowano filtr Gaussa 3x3\n");
}

void szum_pieprz_sol(struct ObrazPGM* obraz, int procent)
{
	if (obraz == NULL || obraz->piksele == NULL) return;
	for (int i = 0; i < obraz->wysokosc; i++)
	{
		for (int j = 0; j < obraz->szerokosc; j++)
		{
			if (rand() % 100 < procent)
			{
				obraz->piksele[i][j] = (rand() % 2 == 0) ? 0 : obraz->max_szarosc;
			}
		}
	}
	printf("Dodano szum pieprz i sol (%d%%)\n", procent);
}

void histogram_i_statystyki(struct ObrazPGM* obraz)
{
	if (obraz == NULL || obraz->piksele == NULL) return;

	int* hist = calloc(obraz->max_szarosc + 1, sizeof(int));
	if (hist == NULL) return;

	long long suma = 0;
	int min_val = obraz->max_szarosc, max_val = 0;

	for (int i = 0; i < obraz->wysokosc; i++)
	{
		for (int j = 0; j < obraz->szerokosc; j++)
		{
			int wartosc = obraz->piksele[i][j];
			if (wartosc <= obraz->max_szarosc) hist[wartosc]++;

			suma += wartosc;
			if (wartosc < min_val) min_val = wartosc;
			if (wartosc > max_val) max_val = wartosc;
		}
	}
	double srednia = (double)suma / (obraz->szerokosc * obraz->wysokosc);
	printf("\nSTATYSTYKI OBRAZU\n");
	printf("Min: %d  Max: %d  Srednia: %.2f\n", min_val, max_val, srednia);

	char nazwa_csv[120];
	sprintf(nazwa_csv, "%s_hist.csv", obraz->nazwa_obrazu);
	FILE* f = fopen(nazwa_csv, "w");
	if (f)
	{
		fprintf(f, "Wartosc;Ilosc\n");
		for (int i = 0; i <= obraz->max_szarosc; i++)
		{
			if (hist[i] > 0) fprintf(f, "%d;%d\n", i, hist[i]);
		}
		fclose(f);
		printf("Zapisano histogram do: %s\n", nazwa_csv);
	}
	free(hist);
}

void dodaj_do_bazy(struct ObrazPGM** baza, int* rozmiar)
{
	(*rozmiar)++;
	struct ObrazPGM* temp = realloc(*baza, *rozmiar * sizeof(struct ObrazPGM));

	if (temp != NULL)
	{
		*baza = temp;
		(*baza)[*rozmiar - 1].piksele = NULL;

		printf("Podaj nazwe pliku: ");
		char nazwa[100];
		scanf(" %s", nazwa);
		odczytaj_obraz_pgm(nazwa, &((*baza)[*rozmiar - 1]));

		if ((*baza)[*rozmiar - 1].piksele == NULL)
		{
			(*rozmiar)--;

			if (*rozmiar > 0)
			{
				struct ObrazPGM* temp_mniejszy = realloc(*baza, *rozmiar * sizeof(struct ObrazPGM));
				if (temp_mniejszy != NULL)
				{
					*baza = temp_mniejszy;
				}
			}
			else
			{
				free(*baza);
				*baza = NULL;
			}
			printf("Anulowano dodawanie - baza nie zostala powiekszona.\n");
		}
	}
	else
	{
		(*rozmiar)--;
		printf("Blad alokacji pamieci!\n");
	}
}

void usun_z_bazy(struct ObrazPGM** baza, int* rozmiar, int indeks)
{
	if (indeks < 0 || indeks >= *rozmiar)
	{
		return;
	}

	zwolnij_pamiec(&(*baza)[indeks]);

	if (indeks != *rozmiar - 1)
	{
		(*baza)[indeks] = (*baza)[*rozmiar - 1];
	}

	(*rozmiar)--;

	if (*rozmiar > 0)
	{
		struct ObrazPGM* temp = realloc(*baza, *rozmiar * sizeof(struct ObrazPGM));
		if (temp != NULL)
		{
			*baza = temp;
		}
	}
	else
	{
		free(*baza);
		*baza = NULL;
	}
	printf("Usunieto element\n");
}

void wyswietl_baze(struct ObrazPGM* baza, int rozmiar, int aktywny)
{
	printf("\nBAZA OBRAZOW\n");
	if (rozmiar == 0)
	{
		printf("(Baza jest pusta)\n");
	}
	else
	{
		for (int i = 0; i < rozmiar; i++)
		{
			printf("%d. %s [%dx%d]", i + 1, baza[i].nazwa_obrazu, baza[i].szerokosc, baza[i].wysokosc);
			if (i == aktywny)
			{
				printf("AKTYWNY");
			}
			printf("\n");
		}
	}
}

void wybory()
{
	printf("\nMENU GLOWNE\n");
	printf("1) Dodaj do tablicy\n");
	printf("2) Usun obraz z bazy\n");
	printf("3) Wybierz aktywny obraz\n");
	printf("4) Pokaz baze obrazow\n");
	printf("5) Zapisz aktywny obraz\n");
	printf("6) Statystyki i Histogram\n");
	printf("7) Negatyw obrazu\n");
	printf("8) Odbicie lustrzane\n");
	printf("9) Obrot obrazu\n");
	printf("10) Dodaj szum\n");
	printf("11) Filtr Gaussa\n");
	printf("0) Zakoncz program\n");
	printf("Twoj wybor: ");
}

void generuj(struct ObrazPGM** baza, int* rozmiar)
{
	int szerokosc, wysokosc;
	printf("Szerokosc: "); 
	scanf("%d", &szerokosc);
	printf("Wysokosc: ");  
	scanf("%d", &wysokosc);

	
	*baza = realloc(*baza, (*rozmiar + 1) * sizeof(struct ObrazPGM));
	struct ObrazPGM* img = &(*baza)[*rozmiar];
	(*rozmiar)++;

	img->szerokosc = szerokosc;
	img->wysokosc = wysokosc;
	img->max_szarosc = 255;
	strcpy(img->nazwa_obrazu, "nowy_obraz");

	img->piksele = malloc(wysokosc * sizeof(int*));

	for (int i = 0; i < wysokosc; i++)
	{
		img->piksele[i] = malloc(szerokosc * sizeof(int));

		for (int j = 0; j < szerokosc; j++) 
		{
			// Im dalej w prawo (j), tym jaœniej
			if (szerokosc > 1)
				img->piksele[i][j] = (j * 255) / (szerokosc - 1);
			else
				img->piksele[i][j] = 0;
		}
	}
	printf("wygenerowano obraz\n");
}

int main()
{
	srand(time(NULL));

	struct ObrazPGM* baza = NULL;
	int rozmiar_bazy = 0;
	int aktywny_indeks = -1;

	int wybor = -1;
	char nazwa_pliku[100];

	while (wybor != 0)
	{
		struct ObrazPGM* wybrany_obraz = NULL;
		if (rozmiar_bazy > 0 && aktywny_indeks >= 0 && aktywny_indeks < rozmiar_bazy)
		{
			wybrany_obraz = &baza[aktywny_indeks];
		}
		else
		{
			aktywny_indeks = -1;
		}

		printf("\n|Baza: %d obrazow| ", rozmiar_bazy);
		if (wybrany_obraz)
		{
			printf("|Aktywny: %s|", wybrany_obraz->nazwa_obrazu);
		}
		else
		{
			printf("|Brak aktywnego|");
		}

		wybory();
		wybor = lepszyScanfDoInta();

		switch (wybor)
		{
		case 1: // Dodaj
			dodaj_do_bazy(&baza, &rozmiar_bazy);
			if (rozmiar_bazy == 1)
			{
				aktywny_indeks = 0;
			}
			break;

		case 2: // Usun
			wyswietl_baze(baza, rozmiar_bazy, aktywny_indeks);
			if (rozmiar_bazy > 0)
			{
				printf("Podaj numer do usuniecia: ");
				int nr = lepszyScanfDoInta();
				if (nr >= 1 && nr <= rozmiar_bazy)
				{
					usun_z_bazy(&baza, &rozmiar_bazy, nr - 1);

					if (aktywny_indeks >= rozmiar_bazy)
					{
						aktywny_indeks = rozmiar_bazy - 1;
					}
				}
				else printf("Niepoprawny numer\n");
			}
			break;

		case 3: // Wybierz aktywny
			wyswietl_baze(baza, rozmiar_bazy, aktywny_indeks);
			if (rozmiar_bazy > 0)
			{
				printf("Wybierz numer: ");
				int nr = lepszyScanfDoInta();
				if (nr >= 1 && nr <= rozmiar_bazy)
				{
					aktywny_indeks = nr - 1;
				}
				else printf("Niepoprawny numer\n");
			}
			break;

		case 4: // Pokaz baze
			wyswietl_baze(baza, rozmiar_bazy, aktywny_indeks);
			break;

		case 5: // Zapisz
			if (wybrany_obraz)
			{
				printf("Podaj nazwe do zapisu: ");
				scanf(" %s", nazwa_pliku);
				zapisz_obraz_pgm(nazwa_pliku, wybrany_obraz);
			}
			else printf("Najpierw wybierz obraz (opcja 3)\n");
			break;

		case 6: // Statystyki
			if (wybrany_obraz)
			{
				histogram_i_statystyki(wybrany_obraz);
			}
			else printf("Najpierw wybierz obraz (opcja 3)\n");
			break;

		case 7: // Negatyw
			if (wybrany_obraz)
			{
				negatyw(wybrany_obraz);
			}
			else printf("Najpierw wybierz obraz (opcja 3)\n");
			break;

		case 8: // Odbicie
			if (wybrany_obraz)
			{
				printf("1. Poziom \n2. Pion: ");
				int os = lepszyScanfDoInta();
				odbicie_lustrzane(wybrany_obraz, os);
			}
			else printf("Najpierw wybierz obraz (opcja 3)\n");
			break;

		case 9: // Obrot
			if (wybrany_obraz)
			{
				printf("Kat (90/180/270): ");
				int kat = lepszyScanfDoInta();
				for (int i = 0; i < kat / 90; i++)
				{
					obrot_90(wybrany_obraz);
				}
			}
			else printf("Najpierw wybierz obraz (opcja 3)\n");
			break;

		case 10: // Szum
			if (wybrany_obraz)
			{
				printf("Procent: ");
				int proc = lepszyScanfDoInta();
				szum_pieprz_sol(wybrany_obraz, proc);
			}
			else printf("Najpierw wybierz obraz (opcja 3)\n");
			break;

		case 11: // Gauss
			if (wybrany_obraz)
			{
				filtr_gaussa(wybrany_obraz);
			}
			else printf("Najpierw wybierz obraz (opcja 3)\n");
			break;
		case 12:
			generuj(&baza, &rozmiar_bazy);
			if (rozmiar_bazy > 0) 
			{
				aktywny_indeks = rozmiar_bazy - 1;
			}
			break;
		case 0: // Koniec
			for (int i = 0; i < rozmiar_bazy; i++)
			{
				zwolnij_pamiec(&baza[i]);
			}
			free(baza);
			printf("Koniec\n");
			break;

		default:
			printf("Zla opcja\n");
			break;
		}
	}
	return 0;
}