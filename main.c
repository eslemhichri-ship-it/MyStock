#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct {
    int id;
    char nom[50];
    char type[50];
    int quantite;
    int stockMin;
} Matiere;

typedef struct Cellule {
    Matiere m;
    struct Cellule* suivant;
} Cellule;

Cellule* tete = NULL;

void ajouterMatiere() {
    Cellule* nouv = (Cellule*)malloc(sizeof(Cellule));
    printf("ID: "); scanf("%d", &nouv->m.id);
    printf("Nom: "); scanf("%s", nouv->m.nom);
    printf("Type: "); scanf("%s", nouv->m.type);
    printf("Quantite: "); scanf("%d", &nouv->m.quantite);
    printf("Stock minimum: "); scanf("%d", &nouv->m.stockMin);
    nouv->suivant = tete;
    tete = nouv;
    printf(" Matiere ajoutee avec succes\n");
}

void afficherMatieres() {
    printf("\n--- Liste des matieres ---\n");
    Cellule* p = tete;
    while (p != NULL) {
        printf("ID: %d | Nom: %s | Type: %s | Quantite: %d\n",
               p->m.id, p->m.nom, p->m.type, p->m.quantite);
        p = p->suivant;
    }
}

void rechercherMatiere() {
    int id;
    printf("Entrer ID: "); scanf("%d", &id);
    Cellule* p = tete;
    while (p != NULL) {
        if (p->m.id == id) {
            printf("Trouve: %s (Quantite: %d)\n",
                   p->m.nom, p->m.quantite);
            return;
        }
        p = p->suivant;
    }
    printf(" Matiere non trouvee\n");
}

void supprimerMatiere() {
    int id;
    printf("Entrer ID a supprimer: "); scanf("%d", &id);
    Cellule *p = tete, *prec = NULL;
    while (p != NULL) {
        if (p->m.id == id) {
            if (prec == NULL) tete = p->suivant;
            else prec->suivant = p->suivant;
            free(p);
            printf(" Supprimee\n");
            return;
        }
        prec = p;
        p = p->suivant;
    }
    printf(" Non trouvee\n");
}

void entreeStockM1() {
    int id, qte;
    printf("ID matiere: "); scanf("%d", &id);
    printf("Quantite a ajouter: "); scanf("%d", &qte);
    Cellule* p = tete;
    while (p != NULL) {
        if (p->m.id == id) {
            p->m.quantite += qte;
            printf(" Stock mis a jour\n");
            return;
        }
        p = p->suivant;
    }
    printf(" Matiere non trouvee\n");
}

void sortieStockM1() {
    int id, qte;
    printf("ID matiere: "); scanf("%d", &id);
    printf("Quantite a retirer: "); scanf("%d", &qte);
    Cellule* p = tete;
    while (p != NULL) {
        if (p->m.id == id) {
            if (p->m.quantite >= qte) {
                p->m.quantite -= qte;
                printf(" Sortie effectuee\n");
            } else printf(" Stock insuffisant\n");
            return;
        }
        p = p->suivant;
    }
    printf(" Matiere non trouvee\n");
}

void verifierStock() {
    Cellule* p = tete;
    while (p != NULL) {
        if (p->m.quantite <= p->m.stockMin) {
            printf(" Alerte: %s en rupture (Qte: %d)\n",
                   p->m.nom, p->m.quantite);
        }
        p = p->suivant;
    }
}

void menuModule1() {
    int choix;
    do {
        printf("\n===== MENU MODULE 1 =====\n");
        printf("1. Ajouter matiere\n");
        printf("2. Afficher matieres\n");
	printf("3. Rechercher matiere\n");
	printf("4. Supprimer matiere\n");
	printf("5. Entree stock\n");
	printf("6. Sortie stock\n");
	printf("7. Verifier alertes\n");
	printf("0. Retour\n");
	scanf("%d", &choix);
        switch (choix) {
            case 1: ajouterMatiere(); break;
            case 2: afficherMatieres(); break;
            case 3: rechercherMatiere(); break;
            case 4: supprimerMatiere(); break;
            case 5: entreeStockM1(); break;
            case 6: sortieStockM1(); break;
            case 7: verifierStock(); break;
        }
    } while (choix != 0);
}



struct FicheOF {
    char ref[30];
    int qte;
    char etat[20];
    int idLot;
    struct FicheOF *next;
};

struct Depot {
    char art[30];
    float qteStock;
};

struct FicheOF* ajouter_of(struct FicheOF *head, int n) {
    struct FicheOF *nouveau = malloc(sizeof(struct FicheOF));
    printf("Reference: "); scanf("%s", nouveau->ref);
    printf("Quantite: "); scanf("%d", &nouveau->qte);
    nouveau->idLot = 2000 + n;
    strcpy(nouveau->etat, "En attente");
    nouveau->next = head;
    return nouveau;
}

void menuModule2() {
    struct FicheOF *ma_liste = NULL;
    struct Depot stock = {"Tissu", 300};
    int n=0, choix;
    do {
        printf("\n===== MODULE 2 =====\n");
        printf("1 Ajouter OF\n2 Sortie stock\n0 Retour\n");
        scanf("%d",&choix);
        if(choix==1) ma_liste = ajouter_of(ma_liste,n++);
    } while(choix!=0);
}


struct Produit {
    char ref[30];
    char categorie[30];
    int quantite;
};

struct Client {
    int id;
    char nom[50];
};

struct Commande {
    int id;
    int idClient;
    char refProduit[30];
    int quantite;
};

struct Stock {
    char refProduit[30];
    int quantite;
    char emplacement[30];
};

struct Lot {
    char refProduit[30];
    char numLot[20];
    char datePeremption[20];
};



typedef struct CelluleProduit {
    struct Produit p;
    struct CelluleProduit* suivant;
} CelluleProduit;

typedef struct CelluleClient {
    struct Client c;
    struct CelluleClient* suivant;
} CelluleClient;

typedef struct CelluleCommande {
    struct Commande cmd;
    struct CelluleCommande* suivant;
} CelluleCommande;

typedef struct CelluleStock {
    struct Stock s;
    struct CelluleStock* suivant;
} CelluleStock;

typedef struct CelluleLot {
    struct Lot l;
    struct CelluleLot* suivant;
} CelluleLot;



CelluleProduit* teteProduit = NULL;
CelluleClient* teteClient = NULL;
CelluleCommande* teteCommande = NULL;
CelluleStock* teteStock = NULL;
CelluleLot* teteLot = NULL;



void ajouterProduit() {
    CelluleProduit* nouv = malloc(sizeof(CelluleProduit));

    printf("Reference: ");
    scanf("%s", nouv->p.ref);

    printf("Categorie: ");
    scanf("%s", nouv->p.categorie);

    printf("Quantite: ");
    scanf("%d", &nouv->p.quantite);

    nouv->suivant = teteProduit;
    teteProduit = nouv;
}

void afficherProduits() {
    CelluleProduit* p = teteProduit;

    while(p != NULL) {
        printf("%s | %s | %d\n", p->p.ref, p->p.categorie, p->p.quantite);
        p = p->suivant;
    }
}



void entreeStock() {
    char ref[30];
    int qte;

    printf("Reference produit: ");
    scanf("%s", ref);

    printf("Quantite ajoutee: ");
    scanf("%d", &qte);

    CelluleProduit* p = teteProduit;

    while(p != NULL) {
        if(strcmp(p->p.ref, ref) == 0) {
            p->p.quantite += qte;
            printf("Stock mis a jour.\n");
            return;
        }
        p = p->suivant;
    }

    printf("Produit non trouve.\n");
}



void sortieStock() {
    char ref[30];
    int qte;

    printf("Reference produit: ");
    scanf("%s", ref);

    printf("Quantite sortie: ");
    scanf("%d", &qte);

    CelluleProduit* p = teteProduit;

    while(p != NULL) {
        if(strcmp(p->p.ref, ref) == 0) {
            if(p->p.quantite >= qte) {
                p->p.quantite -= qte;
                printf("Sortie effectuee.\n");
            } else {
                printf("Stock insuffisant !\n");
            }
            return;
        }
        p = p->suivant;
    }

    printf("Produit non trouve.\n");
}


void ajouterClient() {
    CelluleClient* nouv = malloc(sizeof(CelluleClient));

    printf("ID: ");
    scanf("%d", &nouv->c.id);

    printf("Nom: ");
    scanf("%s", nouv->c.nom);

    nouv->suivant = teteClient;
    teteClient = nouv;
}


void creerCommande() {
    CelluleCommande* nouv = malloc(sizeof(CelluleCommande));

    printf("ID commande: ");
    scanf("%d", &nouv->cmd.id);

    printf("ID client: ");
    scanf("%d", &nouv->cmd.idClient);

    printf("Reference produit: ");
    scanf("%s", nouv->cmd.refProduit);

    printf("Quantite: ");
    scanf("%d", &nouv->cmd.quantite);

    nouv->suivant = teteCommande;
    teteCommande = nouv;
}



void affecterEmplacement() {
    CelluleStock* nouv = malloc(sizeof(CelluleStock));

    printf("Reference produit: ");
    scanf("%s", nouv->s.refProduit);

    printf("Quantite: ");
    scanf("%d", &nouv->s.quantite);

    printf("Emplacement: ");
    scanf("%s", nouv->s.emplacement);

    nouv->suivant = teteStock;
    teteStock = nouv;
}



void ajouterLot() {
    CelluleLot* nouv = malloc(sizeof(CelluleLot));

    printf("Reference produit: ");
    scanf("%s", nouv->l.refProduit);

    printf("Numero lot: ");
    scanf("%s", nouv->l.numLot);

    printf("Date peremption: ");
    scanf("%s", nouv->l.datePeremption);

    nouv->suivant = teteLot;
    teteLot = nouv;
}


void afficherStockDisponible() {
    printf("\n--- STOCK DISPONIBLE ---\n");

    CelluleProduit* p = teteProduit;

    while(p != NULL) {
        printf("%s : %d\n", p->p.ref, p->p.quantite);
        p = p->suivant;
    }
}

void menuModule3() {
    int choix;

    do {
        printf("\n===== MENU MODULE 3 =====\n");
        printf("1. Ajouter produit\n");
        printf("2. Entree stock\n");
        printf("3. Sortie stock\n");
        printf("4. Ajouter client\n");
        printf("5. Creer commande\n");
        printf("6. Affecter emplacement\n");
        printf("7. Ajouter lot\n");
        printf("8. Afficher produits\n");
        printf("9. Tableau de bord\n");
        printf("0. Quitter\n");
        printf("Choix: ");
        scanf("%d", &choix);

        switch(choix) {
            case 1: ajouterProduit(); break;
            case 2: entreeStock(); break;
            case 3: sortieStock(); break;
            case 4: ajouterClient(); break;
            case 5: creerCommande(); break;
            case 6: affecterEmplacement(); break;
            case 7: ajouterLot(); break;
            case 8: afficherProduits(); break;
            case 9: afficherStockDisponible(); break;
        }

    } while(choix != 0);
}

//////////////////// MAIN GLOBAL ////////////////////

int main() {
    int choix;
    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Gestion des matières premières\n");
	printf("2. Gestion des matières en cours de production (WIP)\n");
	printf("3. Gestion du stock des produits finis\n");
        scanf("%d", &choix);

        switch(choix) {
            case 1: menuModule1(); break;
            case 2: menuModule2(); break;
            case 3: menuModule3(); break;
        }

    } while(choix != 0);

    return 0;
}
