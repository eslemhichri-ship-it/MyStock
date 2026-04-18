#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Structure matière première
typedef struct {
    int id;
    char nom[50];
    char type[50];
    int quantite;
    int stockMin;
} Matiere;

// Tableau de stockage
Matiere stock[MAX];
int nbMatieres = 0;

// ---------- Fonctions ----------

void ajouterMatiere() {
    if (nbMatieres < MAX) {
        printf("ID: ");
        scanf("%d", &stock[nbMatieres].id);

        printf("Nom: ");
        scanf("%s", stock[nbMatieres].nom);

        printf("Type: ");
        scanf("%s", stock[nbMatieres].type);

        printf("Quantite: ");
        scanf("%d", &stock[nbMatieres].quantite);

        printf("Stock minimum: ");
        scanf("%d", &stock[nbMatieres].stockMin);

        nbMatieres++;
        printf("Matiere ajoutee avec succes\n");
    } else {
        printf("Stock plein\n");
    }
}

void afficherMatieres() {
    printf("\n--- Liste des matieres ---\n");

    for (int i = 0; i < nbMatieres; i++) {
        printf("ID: %d | Nom: %s | Type: %s | Quantite: %d\n",
               stock[i].id,
               stock[i].nom,
               stock[i].type,
               stock[i].quantite);
    }
}

void rechercherMatiere() {
    int id;
    printf("Entrer ID: ");
    scanf("%d", &id);

    for (int i = 0; i < nbMatieres; i++) {
        if (stock[i].id == id) {
            printf("Trouve: %s (Quantite: %d)\n",
                   stock[i].nom,
                   stock[i].quantite);
            return;
        }
    }

    printf("Matiere non trouvee\n");
}

void supprimerMatiere() {
    int id;
    printf("Entrer ID a supprimer: ");
    scanf("%d", &id);

    for (int i = 0; i < nbMatieres; i++) {
        if (stock[i].id == id) {
            for (int j = i; j < nbMatieres - 1; j++) {
                stock[j] = stock[j + 1];
            }
            nbMatieres--;
            printf("Supprimee\n");
            return;
        }
    }

    printf("Non trouvee\n");
}

void entreeStock() {
    int id, qte;
    printf("ID matiere: ");
    scanf("%d", &id);

    printf("Quantite a ajouter: ");
    scanf("%d", &qte);

    for (int i = 0; i < nbMatieres; i++) {
        if (stock[i].id == id) {
            stock[i].quantite += qte;
            printf("Stock mis a jour\n");
            return;
        }
    }

    printf("Matiere non trouvee\n");
}

void sortieStock() {
    int id, qte;
    printf("ID matiere: ");
    scanf("%d", &id);

    printf("Quantite a retirer: ");
    scanf("%d", &qte);

    for (int i = 0; i < nbMatieres; i++) {
        if (stock[i].id == id) {
            if (stock[i].quantite >= qte) {
                stock[i].quantite -= qte;
                printf("Sortie effectuee\n");
            } else {
                printf("Stock insuffisant\n");
            }
            return;
        }
    }

    printf("Matiere non trouvee\n");
}

void verifierStock() {
    for (int i = 0; i < nbMatieres; i++) {
        if (stock[i].quantite <= stock[i].stockMin) {
            printf("Alerte: %s en rupture (Qte: %d)\n",
                   stock[i].nom,
                   stock[i].quantite);
        }
    }
}

// ---------- MENU ----------

void menu1() {
    int choix;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Ajouter matiere\n");
        printf("2. Afficher matieres\n");
        printf("3. Rechercher matiere\n");
        printf("4. Supprimer matiere\n");
        printf("5. Entree stock\n");
        printf("6. Sortie stock\n");
        printf("7. Verifier alertes\n");
        printf("0. Quitter\n");

        printf("Choix: ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterMatiere(); break;
            case 2: afficherMatieres(); break;
            case 3: rechercherMatiere(); break;
            case 4: supprimerMatiere(); break;
            case 5: entreeStock(); break;
            case 6: sortieStock(); break;
            case 7: verifierStock(); break;
        }

    } while (choix != 0);
}

// ---------- MAIN ----------


struct FicheOF {
    char ref[30];
    int qte;
    char etat[20];
    int idLot;
};

struct Depot {
    char art[30];
    float qteStock;
};

// Procédure 1
void cree_ordre(struct FicheOF *f, int n) {
    printf("\n--- Creation de l'Ordre n%d ---\n", n+1);

    printf("Reference: ");
    scanf("%29s", f->ref);

    do {
        printf("Quantite: ");
        scanf("%d", &f->qte);
    } while (f->qte <= 0);

    f->idLot = 2000 + n;
    strcpy(f->etat, "En attente");

    printf("=> OK: Ordre cree avec succes!\n");
}

// Procédure 2
void gestion_magasin(struct Depot *d) {
    float v;

    printf("\n--- Sortie du Stock (%s) ---\n", d->art);
    printf("Quantite a sortir: ");
    scanf("%f", &v);

    if (v <= 0) {
        printf("Quantite invalide!\n");
        return;
    }

    if (d->qteStock >= v) {
        d->qteStock -= v;
        printf("Il reste %.2f en stock.\n", d->qteStock);
    } else {
        printf("Stock insuffisant!\n");
    }
}

// Procédure 3
void mise_a_jour_wip(struct FicheOF *f) {
    int s;

    printf("\n--- Suivi WIP pour %s ---\n", f->ref);
    printf("1. En cours\n2. Fini\nChoix: ");
    scanf("%d", &s);

    switch(s) {
        case 1: strcpy(f->etat, "En cours"); break;
        case 2: strcpy(f->etat, "Fini"); break;
        default: printf("Choix invalide!\n");
    }
}

// Procédure 4
void controle_rebuts(struct FicheOF *f) {
    int r;

    printf("\n--- Controle Qualite ---\n");
    printf("Pieces defectueuses: ");
    scanf("%d", &r);

    if (r < 0 || r > f->qte) {
        printf("Valeur invalide!\n");
        return;
    }

    printf("Rebuts: %d | Bonnes pieces: %d\n", r, f->qte - r);
}

// Procédure 5
void cloture_transfert(struct FicheOF *f, float *stock_PF) {
    if (strcmp(f->etat, "Fini") == 0) {
        *stock_PF += f->qte;
        strcpy(f->etat, "Cloture");

        printf("\nOF cloture avec succes!\n");
        printf("Stock PF = %.2f\n", *stock_PF);
    } else {
        printf("Erreur: OF non fini!\n");
    }
}

// Procédure 6
void chercher_ordre(struct FicheOF tab[], int n) {
    char ref_recherche[30];
    int trouve = 0;

    printf("\nReference a chercher: ");
    scanf("%29s", ref_recherche);

    for (int i = 0; i < n; i++) {
        if (strcmp(tab[i].ref, ref_recherche) == 0) {
            printf("Trouve -> Lot:%d | Ref:%s | Qte:%d | Etat:%s\n",
                   tab[i].idLot, tab[i].ref, tab[i].qte, tab[i].etat);
            trouve = 1;
            break;
        }
    }

    if (!trouve)
        printf("Aucun resultat.\n");
}

// MAIN
int menu2() {
    struct FicheOF tab_of[MAX_OF];
    struct Depot stock = {"Tissu Denim", 300.0};

    int total_of = 0;
    int menu;
    float stock_pf = 0;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Ajouter OF\n");
        printf("2. Sortie stock\n");
        printf("3. WIP\n");
        printf("4. Rebuts\n");
        printf("5. Afficher OF\n");
        printf("6. Cloture\n");
        printf("7. Recherche\n");
        printf("0. Quitter\n");
        printf("Choix: ");
        scanf("%d", &menu);

        switch(menu) {

        case 1:
            if (total_of < MAX_OF) {
                cree_ordre(&tab_of[total_of], total_of);
                total_of++;
            } else {
                printf("Table pleine!\n");
            }
            break;

        case 2:
            gestion_magasin(&stock);
            break;

        case 3:
            if (total_of > 0)
                mise_a_jour_wip(&tab_of[total_of-1]);
            else
                printf("Aucun OF.\n");
            break;

        case 4:
            if (total_of > 0)
                controle_rebuts(&tab_of[total_of-1]);
            else
                printf("Aucun OF.\n");
            break;

        case 5:
            for(int i = 0; i < total_of; i++) {
                printf("[%d] Lot:%d | Ref:%s | Qte:%d | Etat:%s\n",
                       i+1, tab_of[i].idLot, tab_of[i].ref,
                       tab_of[i].qte, tab_of[i].etat);
            }
            break;

        case 6:
            if (total_of > 0)
                cloture_transfert(&tab_of[total_of-1], &stock_pf);
            else
                printf("Aucun OF.\n");
            break;

        case 7:
            if (total_of > 0)
                chercher_ordre(tab_of, total_of);
            else
                printf("Table vide!\n");
            break;
        }

    } while(menu != 0);

    return 0;
}


// ================= STRUCTURES =================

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

// ================= PRODUITS =================

void ajouterProduit(struct Produit p[], int *n) {
    printf("Reference: ");
    scanf("%s", p[*n].ref);

    printf("Categorie: ");
    scanf("%s", p[*n].categorie);

    printf("Quantite: ");
    scanf("%d", &p[*n].quantite);

    (*n)++;
}

void afficherProduits(struct Produit p[], int n) {
    for(int i=0; i<n; i++) {
        printf("%s | %s | %d\n", p[i].ref, p[i].categorie, p[i].quantite);
    }
}

// ================= ENTREE STOCK =================

void entreeStock(struct Produit p[], int n) {
    char ref[30];
    int qte;

    printf("Reference produit: ");
    scanf("%s", ref);

    printf("Quantite ajoutee: ");
    scanf("%d", &qte);

    for(int i=0; i<n; i++) {
        if(strcmp(p[i].ref, ref) == 0) {
            p[i].quantite += qte;
            printf("Stock mis a jour.\n");
            return;
        }
    }

    printf("Produit non trouve.\n");
}

// ================= SORTIE STOCK =================

void sortieStock(struct Produit p[], int n) {
    char ref[30];
    int qte;

    printf("Reference produit: ");
    scanf("%s", ref);

    printf("Quantite sortie: ");
    scanf("%d", &qte);

    for(int i=0; i<n; i++) {
        if(strcmp(p[i].ref, ref) == 0) {
            if(p[i].quantite >= qte) {
                p[i].quantite -= qte;
                printf("Sortie effectuee.\n");
            } else {
                printf("Stock insuffisant !\n");
            }
            return;
        }
    }

    printf("Produit non trouve.\n");
}

// ================= CLIENTS =================

void ajouterClient(struct Client c[], int *n) {
    printf("ID: ");
    scanf("%d", &c[*n].id);

    printf("Nom: ");
    scanf("%s", c[*n].nom);

    (*n)++;
}

void afficherClients(struct Client c[], int n) {
    for(int i=0; i<n; i++) {
        printf("%d | %s\n", c[i].id, c[i].nom);
    }
}

// ================= COMMANDES =================

void creerCommande(struct Commande cmd[], int *nCmd) {
    printf("ID commande: ");
    scanf("%d", &cmd[*nCmd].id);

    printf("ID client: ");
    scanf("%d", &cmd[*nCmd].idClient);

    printf("Reference produit: ");
    scanf("%s", cmd[*nCmd].refProduit);

    printf("Quantite: ");
    scanf("%d", &cmd[*nCmd].quantite);

    (*nCmd)++;
}

void afficherCommandes(struct Commande cmd[], int nCmd) {
    for(int i=0; i<nCmd; i++) {
        printf("Cmd %d | Client %d | %s | %d\n",
               cmd[i].id, cmd[i].idClient,
               cmd[i].refProduit, cmd[i].quantite);
    }
}

// ================= EMPLACEMENTS =================

void affecterEmplacement(struct Stock s[], int *n) {
    printf("Reference produit: ");
    scanf("%s", s[*n].refProduit);

    printf("Quantite: ");
    scanf("%d", &s[*n].quantite);

    printf("Emplacement: ");
    scanf("%s", s[*n].emplacement);

    (*n)++;
}

void afficherStockParEmplacement(struct Stock s[], int n) {
    for(int i=0; i<n; i++) {
        printf("%s | %d | %s\n",
               s[i].refProduit,
               s[i].quantite,
               s[i].emplacement);
    }
}

// ================= LOTS =================

void ajouterLot(struct Lot l[], int *n) {
    printf("Reference produit: ");
    scanf("%s", l[*n].refProduit);

    printf("Numero lot: ");
    scanf("%s", l[*n].numLot);

    printf("Date peremption: ");
    scanf("%s", l[*n].datePeremption);

    (*n)++;
}

void afficherLots(struct Lot l[], int n) {
    for(int i=0; i<n; i++) {
        printf("%s | %s | %s\n",
               l[i].refProduit,
               l[i].numLot,
               l[i].datePeremption);
    }
}

// ================= TABLEAU DE BORD =================

void afficherStockDisponible(struct Produit p[], int n) {
    printf("\n--- STOCK DISPONIBLE ---\n");
    for(int i=0; i<n; i++) {
        printf("%s : %d\n", p[i].ref, p[i].quantite);
    }
}

// ================= MAIN =================

int menu3() {
    struct Produit produits[MAX];
    struct Client clients[MAX];
    struct Commande commandes[MAX];
    struct Stock stocks[MAX];
    struct Lot lots[MAX];

    int nP=0, nC=0, nCmd=0, nS=0, nL=0;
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
            case 1: ajouterProduit(produits, &nP); break;
            case 2: entreeStock(produits, nP); break;
            case 3: sortieStock(produits, nP); break;
            case 4: ajouterClient(clients, &nC); break;
            case 5: creerCommande(commandes, &nCmd); break;
            case 6: affecterEmplacement(stocks, &nS); break;
            case 7: ajouterLot(lots, &nL); break;
            case 8: afficherProduits(produits, nP); break;
            case 9: afficherStockDisponible(produits, nP); break;
        }

    } while(choix != 0);


}

int main{
int choix;

    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Gestion du stock des matières premières\n");
        printf("2. Gestion des matières en cours de production (WIP)\n");
        printf("3. Gestion du stock des produits finis\n");
        scanf("%d",&choix);

        if(choix==1) menu1();
        if(choix==2) menu2();
        if(choix==3) menu3();

    } while(choix!=0);

    return 0;

}
