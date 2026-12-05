
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100


typedef enum {
    CONFIRMEE,
    ANNULEE,
    TERMINEE
} Statut;

typedef struct {
    char nom[50];
    int capacite;
    float tarif_horaire;
    char equipements[150];
} Salle;

typedef struct {
    int id;
    char nom_client[50];
    char salle[50];
    char date[11];
    char heure_debut[6];
    char heure_fin[6];
    int nombre_personnes;
    float tarif;
    Statut statut;
} Reservation;



typedef struct CelluleSalle {
    Salle salle;
    struct CelluleSalle *suivant;
} CelluleSalle;

typedef CelluleSalle* ListeSalles;



typedef struct CelluleReservation {
    Reservation reservation;
    struct CelluleReservation *suivant;
} CelluleReservation;

typedef CelluleReservation* ListeReservations;



typedef struct Operation {
    char description[150];
    struct Operation *suivant;
} Operation;

typedef struct {
    Operation *sommet;
} Pile;

int prochain_id = 1;




void initialiser_pile(Pile *p) {
    p->sommet = NULL;
}

void empiler(Pile *p, char description[]) {

    Operation *nouveau = malloc(sizeof(Operation));

    if (nouveau == NULL) {
        printf("Erreur allocation memoire.\n");
        return;
    }

    strcpy(nouveau->description, description);

    nouveau->suivant = p->sommet;

    p->sommet = nouveau;
}

void afficher_historique(Pile p) {

    Operation *courant = p.sommet;

    printf("\n===== HISTORIQUE DES OPERATIONS =====\n");

    if (courant == NULL) {
        printf("Aucune operation.\n");
        return;
    }

    while (courant != NULL) {
        printf("- %s\n", courant->description);
        courant = courant->suivant;
    }
}



void ajouter_salle(ListeSalles *liste) {

    CelluleSalle *nouveau = malloc(sizeof(CelluleSalle));

    if (nouveau == NULL) {
        printf("Erreur allocation memoire.\n");
        return;
    }

    printf("Nom de la salle : ");
    scanf(" %49[^\n]", nouveau->salle.nom);

    printf("Capacite : ");
    scanf("%d", &nouveau->salle.capacite);

    printf("Tarif horaire : ");
    scanf("%f", &nouveau->salle.tarif_horaire);

    printf("Equipements : ");
    scanf(" %149[^\n]", nouveau->salle.equipements);

    if (nouveau->salle.capacite <= 0 ||
        nouveau->salle.tarif_horaire < 0) {

        printf("Donnees invalides.\n");
        free(nouveau);
        return;
    }

    nouveau->suivant = *liste;
    *liste = nouveau;

    printf("Salle ajoutee avec succes.\n");
}

void afficher_salles(ListeSalles liste) {

    CelluleSalle *courant = liste;

    printf("\n===== LISTE DES SALLES =====\n");

    if (courant == NULL) {
        printf("Aucune salle disponible.\n");
        return;
    }

    while (courant != NULL) {

        printf("\nNom : %s\n", courant->salle.nom);
        printf("Capacite : %d personnes\n",
               courant->salle.capacite);

        printf("Tarif horaire : %.2f DT\n",
               courant->salle.tarif_horaire);

        printf("Equipements : %s\n",
               courant->salle.equipements);

        courant = courant->suivant;
    }
}

Salle* rechercher_salle(ListeSalles liste, char nom[]) {

    CelluleSalle *courant = liste;

    while (courant != NULL) {

        if (strcmp(courant->salle.nom, nom) == 0) {
            return &(courant->salle);
        }

        courant = courant->suivant;
    }

    return NULL;
}



int convertir_heure(char heure[]) {

    int h, m;

    if (sscanf(heure, "%d:%d", &h, &m) != 2) {
        return -1;
    }

    if (h < 0 || h > 23 || m < 0 || m > 59) {
        return -1;
    }

    return h * 60 + m;
}




int verifier_capacite(Salle salle, int personnes) {

    if (personnes <= salle.capacite && personnes > 0) {
        return 1;
    }

    return 0;
}




int verifier_disponibilite(
    ListeReservations liste,
    char nom_salle[],
    char date[],
    int debut,
    int fin
) {

    CelluleReservation *courant = liste;

    while (courant != NULL) {

        Reservation r = courant->reservation;

        if (strcmp(r.salle, nom_salle) == 0 &&
            strcmp(r.date, date) == 0 &&
            r.statut == CONFIRMEE) {

            int ancien_debut =
                convertir_heure(r.heure_debut);

            int ancienne_fin =
                convertir_heure(r.heure_fin);

            /* Verification du chevauchement */

            if (debut < ancienne_fin &&
                fin > ancien_debut) {

                return 0;
            }
        }

        courant = courant->suivant;
    }

    return 1;
}




float calculer_cout(float tarif, int debut, int fin) {

    float duree = (fin - debut) / 60.0;

    return tarif * duree;
}




void ajouter_reservation(
    ListeReservations *liste,
    Reservation r
) {

    CelluleReservation *nouveau =
        malloc(sizeof(CelluleReservation));

    if (nouveau == NULL) {
        printf("Erreur allocation memoire.\n");
        return;
    }

    nouveau->reservation = r;

    nouveau->suivant = *liste;

    *liste = nouveau;
}



void generer_facture(Reservation r) {

    char nom_fichier[50];

    sprintf(nom_fichier, "facture_%d.txt", r.id);

    FILE *f = fopen(nom_fichier, "w");

    if (f == NULL) {
        printf("Erreur creation facture.\n");
        return;
    }

    int debut = convertir_heure(r.heure_debut);
    int fin = convertir_heure(r.heure_fin);

    fprintf(f, "========= FACTURE =========\n");

    fprintf(f, "Numero : %d\n", r.id);
    fprintf(f, "Client : %s\n", r.nom_client);
    fprintf(f, "Salle : %s\n", r.salle);
    fprintf(f, "Date : %s\n", r.date);

    fprintf(f, "Debut : %s\n", r.heure_debut);
    fprintf(f, "Fin : %s\n", r.heure_fin);

    fprintf(f, "Duree : %.2f heures\n",
            (fin - debut) / 60.0);

    fprintf(f, "Montant : %.2f DT\n", r.tarif);

    fprintf(f, "Statut : CONFIRMEE\n");

    fprintf(f, "===========================\n");

    fclose(f);

    printf("Facture generee : %s\n", nom_fichier);
}



void saisir_reservation(
    ListeSalles salles,
    ListeReservations *reservations,
    Pile *historique
) {

    Reservation r;
    Salle *salle;

    printf("\nNom du client : ");
    scanf(" %49[^\n]", r.nom_client);

    printf("Nom de la salle : ");
    scanf(" %49[^\n]", r.salle);

    salle = rechercher_salle(salles, r.salle);

    if (salle == NULL) {
        printf("Salle introuvable.\n");
        return;
    }

    printf("Date (AAAA-MM-JJ) : ");
    scanf("%10s", r.date);

    printf("Heure debut (HH:MM) : ");
    scanf("%5s", r.heure_debut);

    printf("Heure fin (HH:MM) : ");
    scanf("%5s", r.heure_fin);

    printf("Nombre de personnes : ");
    scanf("%d", &r.nombre_personnes);

    int debut = convertir_heure(r.heure_debut);
    int fin = convertir_heure(r.heure_fin);



    if (debut < 0 || fin < 0 || debut >= fin) {
        printf("Horaires invalides.\n");
        return;
    }



    if (!verifier_capacite(*salle, r.nombre_personnes)) {
        printf("Capacite insuffisante.\n");
        return;
    }



    if (!verifier_disponibilite(
        *reservations,
        r.salle,
        r.date,
        debut,
        fin
    )) {

        printf("La salle est deja reservee pendant cette periode.\n");
        return;
    }



    r.id = prochain_id++;


    r.tarif = calculer_cout(
        salle->tarif_horaire,
        debut,
        fin
    );

    r.statut = CONFIRMEE;

    ajouter_reservation(reservations, r);

    char message[150];

    sprintf(message,
            "Reservation %d ajoutee pour %s",
            r.id, r.nom_client);

    empiler(historique, message);

    generer_facture(r);

    printf("\nReservation confirmee !\n");
    printf("Identifiant : %d\n", r.id);
    printf("Montant total : %.2f DT\n", r.tarif);
}




void afficher_reservations(ListeReservations liste) {

    CelluleReservation *courant = liste;

    printf("\n===== LISTE DES RESERVATIONS =====\n");

    if (courant == NULL) {
        printf("Aucune reservation.\n");
        return;
    }

    while (courant != NULL) {

        Reservation r = courant->reservation;

        printf("\nID : %d\n", r.id);
        printf("Client : %s\n", r.nom_client);
        printf("Salle : %s\n", r.salle);
        printf("Date : %s\n", r.date);

        printf("Horaire : %s - %s\n",
               r.heure_debut, r.heure_fin);

        printf("Personnes : %d\n", r.nombre_personnes);

        printf("Tarif : %.2f DT\n", r.tarif);

        if (r.statut == CONFIRMEE)
            printf("Statut : CONFIRMEE\n");

        else if (r.statut == ANNULEE)
            printf("Statut : ANNULEE\n");

        else
            printf("Statut : TERMINEE\n");

        courant = courant->suivant;
    }
}



void annuler_reservation(
    ListeReservations liste,
    int id,
    Pile *historique
) {

    CelluleReservation *courant = liste;

    while (courant != NULL) {

        if (courant->reservation.id == id) {

            if (courant->reservation.statut != CONFIRMEE) {
                printf("Cette reservation n'est pas active.\n");
                return;
            }

            courant->reservation.statut = ANNULEE;

            char message[150];

            sprintf(message,
                    "Reservation %d annulee", id);

            empiler(historique, message);

            printf("Reservation annulee.\n");

            return;
        }

        courant = courant->suivant;
    }

    printf("Reservation introuvable.\n");
}




void statistiques(
    ListeSalles salles,
    ListeReservations reservations
) {

    CelluleSalle *s = salles;

    printf("\n===== STATISTIQUES =====\n");

    float total_general = 0;

    while (s != NULL) {

        float chiffre_affaires = 0;
        int nombre = 0;

        CelluleReservation *r = reservations;

        while (r != NULL) {

            if (strcmp(r->reservation.salle,
                       s->salle.nom) == 0 &&
                r->reservation.statut != ANNULEE) {

                chiffre_affaires += r->reservation.tarif;
                nombre++;
            }

            r = r->suivant;
        }

        total_general += chiffre_affaires;

        printf("\nSalle : %s\n", s->salle.nom);
        printf("Reservations : %d\n", nombre);

        printf("Chiffre d'affaires : %.2f DT\n",
               chiffre_affaires);

        s = s->suivant;
    }

    printf("\nChiffre d'affaires total : %.2f DT\n",
           total_general);
}




void sauvegarder_salles(ListeSalles liste) {

    FILE *f = fopen("tarifs.txt", "w");

    if (f == NULL) return;

    CelluleSalle *courant = liste;

    while (courant != NULL) {

        Salle s = courant->salle;

        fprintf(f, "%s|%d|%.2f|%s\n",
                s.nom,
                s.capacite,
                s.tarif_horaire,
                s.equipements);

        courant = courant->suivant;
    }

    fclose(f);
}



void charger_salles(ListeSalles *liste) {

    FILE *f = fopen("tarifs.txt", "r");

    if (f == NULL) return;

    Salle s;

    while (fscanf(f, "%49[^|]|%d|%f|%149[^\n]\n",
                  s.nom,
                  &s.capacite,
                  &s.tarif_horaire,
                  s.equipements) == 4) {

        CelluleSalle *nouveau =
            malloc(sizeof(CelluleSalle));

        if (nouveau == NULL) break;

        nouveau->salle = s;

        nouveau->suivant = *liste;

        *liste = nouveau;
    }

    fclose(f);
}




void sauvegarder_reservations(ListeReservations liste) {

    FILE *f = fopen("reservations.txt", "w");

    if (f == NULL) return;

    CelluleReservation *courant = liste;

    while (courant != NULL) {

        Reservation r = courant->reservation;

        fprintf(f, "%d|%s|%s|%s|%s|%s|%d|%.2f|%d\n",
                r.id,
                r.nom_client,
                r.salle,
                r.date,
                r.heure_debut,
                r.heure_fin,
                r.nombre_personnes,
                r.tarif,
                r.statut);

        courant = courant->suivant;
    }

    fclose(f);
}




void charger_reservations(ListeReservations *liste) {

    FILE *f = fopen("reservations.txt", "r");

    if (f == NULL) return;

    Reservation r;

    int statut;

    while (fscanf(f,
        "%d|%49[^|]|%49[^|]|%10[^|]|%5[^|]|%5[^|]|%d|%f|%d\n",
        &r.id,
        r.nom_client,
        r.salle,
        r.date,
        r.heure_debut,
        r.heure_fin,
        &r.nombre_personnes,
        &r.tarif,
        &statut) == 9) {

        r.statut = (Statut)statut;

        ajouter_reservation(liste, r);

        if (r.id >= prochain_id) {
            prochain_id = r.id + 1;
        }
    }

    fclose(f);
}



void liberer_salles(ListeSalles *liste) {

    CelluleSalle *courant = *liste;

    while (courant != NULL) {

        CelluleSalle *temp = courant;

        courant = courant->suivant;

        free(temp);
    }

    *liste = NULL;
}

void liberer_reservations(ListeReservations *liste) {

    CelluleReservation *courant = *liste;

    while (courant != NULL) {

        CelluleReservation *temp = courant;

        courant = courant->suivant;

        free(temp);
    }

    *liste = NULL;
}

void liberer_pile(Pile *p) {

    while (p->sommet != NULL) {

        Operation *temp = p->sommet;

        p->sommet = p->sommet->suivant;

        free(temp);
    }
}



int main(){

    ListeSalles salles = NULL;
    ListeReservations reservations = NULL;

    Pile historique;

    initialiser_pile(&historique);


    charger_salles(&salles);
    charger_reservations(&reservations);

    int choix;
    int id;

    do {

        printf("\n\n");
        printf("====================================\n");
        printf("   GESTION DES RESERVATIONS DE SALLES\n");
        printf("====================================\n");

        printf("1. Ajouter une salle\n");
        printf("2. Afficher les salles\n");
        printf("3. Ajouter une reservation\n");
        printf("4. Afficher les reservations\n");
        printf("5. Annuler une reservation\n");
        printf("6. Afficher les statistiques\n");
        printf("7. Consulter l'historique\n");
        printf("0. Quitter\n");

        printf("\nVotre choix : ");
        scanf("%d", &choix);

        switch (choix) {

            case 1:
                ajouter_salle(&salles);
                sauvegarder_salles(salles);
                break;

            case 2:
                afficher_salles(salles);
                break;

            case 3:
                saisir_reservation(
                    salles,
                    &reservations,
                    &historique
                );

                sauvegarder_reservations(reservations);
                break;

            case 4:
                afficher_reservations(reservations);
                break;

            case 5:
                printf("ID de la reservation : ");
                scanf("%d", &id);

                annuler_reservation(
                    reservations,
                    id,
                    &historique
                );

                sauvegarder_reservations(reservations);
                break;

            case 6:
                statistiques(salles, reservations);
                break;

            case 7:
                afficher_historique(historique);
                break;

            case 0:
                sauvegarder_salles(salles);
                sauvegarder_reservations(reservations);

                printf("Fermeture du programme.\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);



    liberer_salles(&salles);
    liberer_reservations(&reservations);
    liberer_pile(&historique);

    return 0;
}
