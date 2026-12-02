#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikl* PozicijaArtikla;
typedef struct Racun* PozicijaRacuna;

typedef struct Artikl {
    char naziv[100];
    int kolicina;
    double cijena;
    PozicijaArtikla next;
} Artikl;

typedef struct Racun {
    char datum[11];
    Artikl artikli;
    PozicijaRacuna next;
} Racun;

int sortiraniUnosArtikla(PozicijaArtikla head, char* naziv, int kolicina, double cijena);
int ucitajRacun(PozicijaRacuna head, char* datoteka);
void obrisiRacune(PozicijaRacuna head);

int main(void)
{
    Racun head = { "", { "", 0, 0, NULL }, NULL };
    FILE* datoteka;
    char nazivDatoteke[100];
    char nazivArtikla[100];
    char pocetniDatum[11];
    char zavrsniDatum[11];
    PozicijaRacuna racun;
    PozicijaArtikla artikl;
    int ukupnaKolicina = 0;
    double ukupnaCijena = 0;

    datoteka = fopen("racuni.txt", "r");
    if (datoteka == NULL) {
        printf("Greska pri otvaranju datoteke racuni.txt!\n");
        return 1;
    }

    while (fscanf(datoteka, "%99s", nazivDatoteke) == 1) {
        if (ucitajRacun(&head, nazivDatoteke) != 0) {
            fclose(datoteka);
            obrisiRacune(&head);
            return 1;
        }
    }
    fclose(datoteka);

    printf("Naziv artikla: ");
    if (scanf(" %99[^\n]", nazivArtikla) != 1) {
        obrisiRacune(&head);
        return 1;
    }
    printf("Pocetni datum (YYYY-MM-DD): ");
    if (scanf("%10s", pocetniDatum) != 1) {
        obrisiRacune(&head);
        return 1;
    }
    printf("Zavrsni datum (YYYY-MM-DD): ");
    if (scanf("%10s", zavrsniDatum) != 1) {
        obrisiRacune(&head);
        return 1;
    }

    for (racun = head.next; racun != NULL; racun = racun->next) {
        for (artikl = racun->artikli.next; artikl != NULL; artikl = artikl->next) {
            if (strcmp(artikl->naziv, nazivArtikla) == 0) {
                ukupnaKolicina += artikl->kolicina;
                ukupnaCijena += artikl->kolicina * artikl->cijena;
            }
        }
    }

    printf("Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2f\n", ukupnaCijena);
    obrisiRacune(&head);
    return 0;
}

int sortiraniUnosArtikla(PozicijaArtikla head, char* naziv, int kolicina, double cijena)
{
    PozicijaArtikla prethodni = head;
    PozicijaArtikla novi;

    while (prethodni->next != NULL && strcmp(prethodni->next->naziv, naziv) <= 0)
        prethodni = prethodni->next;

    novi = malloc(sizeof(Artikl));
    if (novi == NULL)
        return 1;

    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->next = prethodni->next;
    prethodni->next = novi;
    return 0;
}

int ucitajRacun(PozicijaRacuna head, char* nazivDatoteke)
{
    FILE* datoteka = fopen(nazivDatoteke, "r");
    PozicijaRacuna novi;
    PozicijaRacuna prethodni;
    char naziv[100];
    int kolicina;
    double cijena;
    int procitano;

    if (datoteka == NULL) {
        printf("Ne mogu otvoriti datoteku %s!\n", nazivDatoteke);
        return 1;
    }

    novi = malloc(sizeof(Racun));
    if (novi == NULL) {
        fclose(datoteka);
        return 1;
    }
    novi->artikli.next = NULL;

    if (fscanf(datoteka, "%10s", novi->datum) != 1) {
        free(novi);
        fclose(datoteka);
        return 1;
    }

    prethodni = head;
    while (prethodni->next != NULL && strcmp(prethodni->next->datum, novi->datum) <= 0)
        prethodni = prethodni->next;

    novi->next = prethodni->next;
    prethodni->next = novi;

    while ((procitano = fscanf(datoteka, " %99[^,], %d, %lf", naziv, &kolicina, &cijena)) == 3) {
        if (sortiraniUnosArtikla(&novi->artikli, naziv, kolicina, cijena) != 0) {
            fclose(datoteka);
            return 1;
        }
    }

    fclose(datoteka);
    return procitano == EOF ? 0 : 1;
}

void obrisiRacune(PozicijaRacuna head)
{
    PozicijaRacuna racun = head->next;

    while (racun != NULL) {
        PozicijaRacuna nextReceipt = racun->next;
        PozicijaArtikla artikl = racun->artikli.next;

        while (artikl != NULL) {
            PozicijaArtikla nextArticle = artikl->next;
            free(artikl);
            artikl = nextArticle;
        }

        free(racun);
        racun = nextReceipt;
    }
}
