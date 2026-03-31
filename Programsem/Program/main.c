#include <stdio.h>
#include <stdlib.h>

typedef struct Proces {
    int id;
    int prioritet;
    struct Proces* sledeci;
} Proces;

Proces* glava = NULL;

// Simulacija mutex-a
int zakljucano = 0; // 0 = slobodno, 1 = zauzeto

void zakljucaj() {
    if (zakljucano) {
        printf("Mutex je zauzet! Cekam...\n");
    }
    zakljucano = 1;
}

void otkljucaj() {
    zakljucano = 0;
}

// Dodavanje procesa
void dodajProces(int id, int prioritet) {
    zakljucaj();

    Proces* novi = (Proces*)malloc(sizeof(Proces));
    novi->id = id;
    novi->prioritet = prioritet;
    novi->sledeci = glava;
    glava = novi;

    otkljucaj();
}

// Ispis liste
void ispisiListu() {
    zakljucaj();

    Proces* temp = glava;
    if (temp == NULL) {
        printf("Lista je prazna!\n");
    }
    while (temp != NULL) {
        printf("ID: %d | Prioritet: %d\n", temp->id, temp->prioritet);
        temp = temp->sledeci;
    }

    otkljucaj();
}

// Upis u fajl
void upisUFajl() {
    if(glava == NULL){
        printf("Lista je prazna, nema nista za upis u fajl!\n");
        return;
    }
    zakljucaj();

    FILE* f = fopen("procesi.txt", "w");
    if (f == NULL) {
        printf("Greska pri otvaranju fajla!\n");
        otkljucaj();
        return;
    }

    Proces* temp = glava;
    while (temp != NULL) {
        fprintf(f, "%d %d\n", temp->id, temp->prioritet);
        temp = temp->sledeci;
    }
    fclose(f);
    printf("Upisano u fajl.\n");

    otkljucaj();
}

// Citanje iz fajla
void citajIzFajla() {
    FILE* f = fopen("procesi.txt", "r");
    if (f == NULL) {
        printf("Greska pri otvaranju fajla!\n");
        return;
    }

    int id, prioritet;
    while (fscanf(f, "%d %d", &id, &prioritet) != EOF) {
        printf("ID: %d | Prioritet: %d\n", id, prioritet);
    }
    fclose(f);
}

// Glavni program
int main() {
    int izbor, id, prioritet;

    do {
        printf("\n--- MENI ---\n");
        printf("1. Dodaj proces\n");
        printf("2. Prikazi listu\n");
        printf("3. Upisi u fajl\n");
        printf("4. Citanje iz fajla\n");
        printf("0. Izlaz\n");
        printf("Izbor: ");
        scanf("%d", &izbor);

        switch (izbor) {
            case 1:
                printf("Unesi ID: ");
                scanf("%d", &id);
                printf("Unesi prioritet: ");
                scanf("%d", &prioritet);
                if (prioritet < 0) {
                    printf("Greska! Prioritet ne moze biti negativan.\n");
                } else {
                    dodajProces(id, prioritet);
                }
                break;
            case 2:
                ispisiListu();
                break;
            case 3:
                upisUFajl();
                break;
            case 4:
                citajIzFajla();
                break;
            case 0:
                printf("Kraj programa.\n");
                break;
            default:
                printf("Pogresan izbor!\n");
        }
    } while (izbor != 0);

    return 0;
}
