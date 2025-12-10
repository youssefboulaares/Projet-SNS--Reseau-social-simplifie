#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define MAX_EMAIL 100
#define MAX_CONTENT 300
#define LINE_BUF 512

typedef struct Publication
{
    char contenu[MAX_CONTENT];
    struct Publication *suivant;
} Publication;

typedef struct Liste
{
    int id;
    struct Liste *suivant;
} Liste;

typedef struct Utilisateur
{
    int id;
    char nom[MAX_NAME];
    char email[MAX_EMAIL];
    Liste *amis;
    Liste *abonnements;
    Publication *publications;
    struct Utilisateur *gauche;
    struct Utilisateur *droit;
} Utilisateur;

typedef struct TLNode
{
    int auteur;
    char contenu[MAX_CONTENT];
    struct TLNode *suivant;
} TLNode;

typedef struct Timeline
{
    TLNode *debut;
    TLNode *fin;
} Timeline;
typedef struct UtilisateurData
{
    int id;
    char nom[MAX_NAME];
    char email[MAX_EMAIL];
} UtilisateurData;
int prochainID = 1;
Utilisateur *creerUtilisateur(int id, const char *nom, const char *email);
Utilisateur *inserer(Utilisateur *racine, int id, const char *nom, const char *email);
Utilisateur *chercher(Utilisateur *racine, int id);
Utilisateur *trouverMin(Utilisateur *racine);
void libererListe(Liste *l);
void libererPublications(Publication *p);
Utilisateur *supprimer(Utilisateur *racine, int id);
void parcourirInfixe(Utilisateur *racine);
void afficherUtilisateurs(Utilisateur *racine);
int trouverMaxID(Utilisateur *racine);
void libererArbre(Utilisateur *racine);
void publier(Utilisateur *u, const char *txt);
void ajouterTimeline(Timeline *t, int auteur, const char *txt);
Timeline *construireTimeline(Utilisateur *u, Utilisateur *racine);
void afficherTimeline(Timeline *t, Utilisateur *racine);
void libererTimeline(Timeline *t);
int estAmi(Utilisateur *u, int id);
int amisEnCommun(Utilisateur *u, Utilisateur *v);
void recommander(Utilisateur *u, Utilisateur *racine);
void ajouterAmi(Utilisateur *racineABR, Utilisateur *u, int idAmi);
void ajouterAbonnement(Utilisateur *u, int idAbo);
int sauvegarderUtilisateurs(Utilisateur *racine, const char *filename);
int chargerUtilisateurs(Utilisateur **racine, const char *filename);
int sauvegarderAmis(Utilisateur *racine, const char *filename);
int sauvegarderAbonnements(Utilisateur *racine, const char *filename);
int chargerAmis(Utilisateur *racine, const char *filename);
int chargerAbonnements(Utilisateur *racine, const char *filename);
int sauvegarderPublications(Utilisateur *racine, const char *filename);
int chargerPublications(Utilisateur *racine, const char *filename);
void sauvegarderTout(Utilisateur *racine);
void chargerTout(Utilisateur **racine);
void menuTimeline(Utilisateur *racine);
void menuRecommandations(Utilisateur *racine);
void menuPublier(Utilisateur *racine);
void menuRelations(Utilisateur *racine);
Utilisateur *creerUtilisateur(int id, const char *nom, const char *email)
{
    Utilisateur *u = malloc(sizeof(Utilisateur));
    if (!u)
    {
        perror("malloc");
        exit(1);
    }
    u->id = id;
    strncpy(u->nom, nom ? nom : "", MAX_NAME - 1);
    u->nom[MAX_NAME - 1] = '\0';
    strncpy(u->email, email ? email : "", MAX_EMAIL - 1);
    u->email[MAX_EMAIL - 1] = '\0';
    u->amis = NULL;
    u->abonnements = NULL;
    u->publications = NULL;
    u->gauche = NULL;
    u->droit = NULL;
    return u;
}

Utilisateur *inserer(Utilisateur *racine, int id, const char *nom, const char *email)
{
    if (racine == NULL)
    {
        return creerUtilisateur(id, nom, email);
    }
    if (id == racine->id)
    {
        return racine;
    }
    if (id < racine->id)
        racine->gauche = inserer(racine->gauche, id, nom, email);
    else
        racine->droit = inserer(racine->droit, id, nom, email);
    return racine;
}

Utilisateur *chercher(Utilisateur *racine, int id)
{
    if (racine == NULL)
        return NULL;
    if (racine->id == id)
        return racine;
    if (id < racine->id)
        return chercher(racine->gauche, id);
    return chercher(racine->droit, id);
}

Utilisateur *trouverMin(Utilisateur *racine)
{
    if (!racine)
        return NULL;
    while (racine->gauche != NULL)
        racine = racine->gauche;
    return racine;
}

void libererListe(Liste *l)
{
    while (l)
    {
        Liste *tmp = l;
        l = l->suivant;
        free(tmp);
    }
}

void libererPublications(Publication *p)
{
    while (p)
    {
        Publication *tmp = p;
        p = p->suivant;
        free(tmp);
    }
}

Utilisateur *supprimer(Utilisateur *racine, int id)
{
    if (racine == NULL)
    {
        return NULL;
    }
    if (id < racine->id)
    {
        racine->gauche = supprimer(racine->gauche, id);
    }
    else if (id > racine->id)
    {
        racine->droit = supprimer(racine->droit, id);
    }
    else
    {
        if (racine->gauche == NULL)
        {
            Utilisateur *tmp = racine->droit;
            libererListe(racine->amis);
            libererListe(racine->abonnements);
            libererPublications(racine->publications);
            free(racine);
            return tmp;
        }
        else if (racine->droit == NULL)
        {
            Utilisateur *tmp = racine->gauche;
            libererListe(racine->amis);
            libererListe(racine->abonnements);
            libererPublications(racine->publications);
            free(racine);
            return tmp;
        }
        Utilisateur *tmp = trouverMin(racine->droit);
        racine->id = tmp->id;
        strncpy(racine->nom, tmp->nom, MAX_NAME);
        strncpy(racine->email, tmp->email, MAX_EMAIL);
        racine->droit = supprimer(racine->droit, tmp->id);
    }
    return racine;
}

void parcourirInfixe(Utilisateur *racine)
{
    if (racine)
    {
        parcourirInfixe(racine->gauche);
        int nbAmis = 0, nbAbo = 0, nbPub = 0;
        Liste *l = racine->amis;
        while (l)
        {
            nbAmis++;
            l = l->suivant;
        }
        l = racine->abonnements;
        while (l)
        {
            nbAbo++;
            l = l->suivant;
        }
        Publication *p = racine->publications;
        while (p)
        {
            nbPub++;
            p = p->suivant;
        }
        printf("  ID: %d | %-20s | %-25s | Amis: %d | Abonnements: %d | Publications: %d\n",
               racine->id, racine->nom, racine->email, nbAmis, nbAbo, nbPub);
        parcourirInfixe(racine->droit);
    }
}

void afficherUtilisateurs(Utilisateur *racine)
{
    printf("\n==================== UTILISATEURS ====================\n");
    if (!racine)
        printf("  Aucun utilisateur\n");
    else
        parcourirInfixe(racine);
    printf("======================================================\n\n");
}

int trouverMaxID(Utilisateur *racine)
{
    if (!racine)
        return 0;
    int maxG = trouverMaxID(racine->gauche);
    int maxD = trouverMaxID(racine->droit);
    int max = racine->id;
    if (maxG > max)
        max = maxG;
    if (maxD > max)
        max = maxD;
    return max;
}

void libererArbre(Utilisateur *racine)
{
    if (racine)
    {
        libererArbre(racine->gauche);
        libererArbre(racine->droit);
        libererListe(racine->amis);
        libererListe(racine->abonnements);
        libererPublications(racine->publications);
        free(racine);
    }
}
void publier(Utilisateur *u, const char *txt)
{
    if (!u || !txt)
        return;
    Publication *p = malloc(sizeof(Publication));
    if (!p)
    {
        perror("malloc");
        exit(1);
    }
    strncpy(p->contenu, txt, MAX_CONTENT - 1);
    p->contenu[MAX_CONTENT - 1] = '\0';
    p->suivant = u->publications;
    u->publications = p;
    printf("✓ Publication ajoutée\n");
}

void ajouterTimeline(Timeline *t, int auteur, const char *txt)
{
    if (!t || !txt)
        return;
    TLNode *n = malloc(sizeof(TLNode));
    if (!n)
    {
        perror("malloc");
        exit(1);
    }
    n->auteur = auteur;
    strncpy(n->contenu, txt, MAX_CONTENT - 1);
    n->contenu[MAX_CONTENT - 1] = '\0';
    n->suivant = NULL;
    if (!t->debut)
    {
        t->debut = t->fin = n;
    }
    else
    {
        t->fin->suivant = n;
        t->fin = n;
    }
}

Timeline *construireTimeline(Utilisateur *u, Utilisateur *racine)
{
    if (!u)
        return NULL;
    Timeline *t = malloc(sizeof(Timeline));
    if (!t)
    {
        perror("malloc");
        exit(1);
    }
    t->debut = t->fin = NULL;

    Publication *p = u->publications;
    while (p)
    {
        ajouterTimeline(t, u->id, p->contenu);
        p = p->suivant;
    }

    Liste *a = u->abonnements;
    while (a)
    {
        Utilisateur *suivi = chercher(racine, a->id);
        if (suivi)
        {
            Publication *q = suivi->publications;
            while (q)
            {
                ajouterTimeline(t, suivi->id, q->contenu);
                q = q->suivant;
            }
        }
        a = a->suivant;
    }
    return t;
}

void afficherTimeline(Timeline *t, Utilisateur *racine)
{
    if (!t)
        return;
    printf("\n╔═════════════════ TIMELINE ═══════════════════╗\n");
    TLNode *cur = t->debut;
    if (!cur)
    {
        printf("  🔭 Aucune publication\n");
    }
    else
    {
        while (cur)
        {
            Utilisateur *auteur = chercher(racine, cur->auteur);
            if (auteur)
                printf("  👤 %s (ID %d)\n", auteur->nom, cur->auteur);
            else
                printf("  👤 Utilisateur %d\n", cur->auteur);
            printf("  💬 %s\n", cur->contenu);
            printf("  ───────────────────────────────────────────────\n");
            cur = cur->suivant;
        }
    }
    printf("╚═══════════════════════════════════════════════╝\n\n");
}

void libererTimeline(Timeline *t)
{
    if (!t)
        return;
    TLNode *cur = t->debut;
    while (cur)
    {
        TLNode *tmp = cur;
        cur = cur->suivant;
        free(tmp);
    }
    free(t);
}

int estAmi(Utilisateur *u, int id)
{
    if (!u)
        return 0;
    Liste *l = u->amis;
    while (l)
    {
        if (l->id == id)
            return 1;
        l = l->suivant;
    }
    return 0;
}

int amisEnCommun(Utilisateur *u, Utilisateur *v)
{
    if (!u || !v)
        return 0;
    int count = 0;
    Liste *l = u->amis;
    while (l)
    {
        if (estAmi(v, l->id))
            count++;
        l = l->suivant;
    }
    return count;
}

void recommander(Utilisateur *u, Utilisateur *racine)
{
    if (!u || !racine)
        return;
    if (racine->gauche)
        recommander(u, racine->gauche);
    if (racine->id != u->id && !estAmi(u, racine->id))
    {
        int c = amisEnCommun(u, racine);
        if (c > 0)
        {
            printf("  👤 %s (ID %d) — %d ami%s en commun\n",
                   racine->nom, racine->id, c, c > 1 ? "s" : "");
        }
    }
    if (racine->droit)
        recommander(u, racine->droit);
}

void ajouterAmi(Utilisateur *racineABR, Utilisateur *u, int ami_id)
{
    if (!racineABR || !u)
        return;
    if (u->id == ami_id)
    {
        printf("✗ Impossible de s'ajouter soi-même.\n");
        return;
    }

    Utilisateur *autre = chercher(racineABR, ami_id);
    if (!autre)
    {
        printf("✗ Utilisateur %d introuvable (impossible d'ajouter comme ami)\n", ami_id);
        return;
    }

    Liste *tmp = u->amis;
    while (tmp)
    {
        if (tmp->id == ami_id)
        {
            return;
        }
        tmp = tmp->suivant;
    }

    Liste *nouveau = malloc(sizeof(Liste));
    if (!nouveau)
    {
        perror("malloc");
        exit(1);
    }
    nouveau->id = ami_id;
    nouveau->suivant = u->amis;
    u->amis = nouveau;

    tmp = autre->amis;
    while (tmp)
    {
        if (tmp->id == u->id)
        {
            return;
        }
        tmp = tmp->suivant;
    }

    Liste *retour = malloc(sizeof(Liste));
    if (!retour)
    {
        perror("malloc");
        exit(1);
    }
    retour->id = u->id;
    retour->suivant = autre->amis;
    autre->amis = retour;

    printf("✓ %s (ID %d) et %s (ID %d) sont maintenant amis\n",
           u->nom, u->id, autre->nom, autre->id);
}

void ajouterAbonnement(Utilisateur *u, int idAbo)
{
    if (!u)
        return;
    Liste *l = u->abonnements;
    while (l)
    {
        if (l->id == idAbo)
        {
            return;
        }
        l = l->suivant;
    }
    l = malloc(sizeof(Liste));
    if (!l)
    {
        perror("malloc");
        exit(1);
    }
    l->id = idAbo;
    l->suivant = u->abonnements;
    u->abonnements = l;
}

void parcours_ecrire_utilisateurs(Utilisateur *tree, FILE *f)
{
    if (!tree)
        return;
    UtilisateurData data;
    data.id = tree->id;
    strncpy(data.nom, tree->nom, MAX_NAME);
    data.nom[MAX_NAME - 1] = '\0';
    strncpy(data.email, tree->email, MAX_EMAIL);
    data.email[MAX_EMAIL - 1] = '\0';
    fwrite(&data, sizeof(UtilisateurData), 1, f);
    parcours_ecrire_utilisateurs(tree->gauche, f);
    parcours_ecrire_utilisateurs(tree->droit, f);
}

int sauvegarderUtilisateurs(Utilisateur *racine, const char *filename)
{
    FILE *f = fopen(filename, "wb");
    if (!f)
    {
        perror("Erreur ouverture fichier utilisateurs");
        return 0;
    }
    parcours_ecrire_utilisateurs(racine, f);
    fclose(f);
    return 1;
}

int chargerUtilisateurs(Utilisateur **racine, const char *filename)
{
    FILE *f = fopen(filename, "rb");
    if (!f)
    {
        return 0;
    }
    UtilisateurData data;
    while (fread(&data, sizeof(UtilisateurData), 1, f) == 1)
    {
        *racine = inserer(*racine, data.id, data.nom, data.email);
    }
    fclose(f);
    return 1;
}
void sauvegarderRelations_rec(Utilisateur *racine, FILE *f, int type)
{
    if (!racine)
        return;
    sauvegarderRelations_rec(racine->gauche, f, type);

    Liste *liste = (type == 0) ? racine->amis : racine->abonnements;
    if (liste)
    {
        fprintf(f, "%d:", racine->id);
        while (liste)
        {
            fprintf(f, " %d", liste->id);
            liste = liste->suivant;
        }
        fprintf(f, "\n");
    }

    sauvegarderRelations_rec(racine->droit, f, type);
}

int sauvegarderAmis(Utilisateur *racine, const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f)
    {
        perror("Erreur ouverture fichier amis");
        return 0;
    }
    sauvegarderRelations_rec(racine, f, 0);
    fclose(f);
    return 1;
}

int sauvegarderAbonnements(Utilisateur *racine, const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f)
    {
        perror("Erreur ouverture fichier abonnements");
        return 0;
    }
    sauvegarderRelations_rec(racine, f, 1);
    fclose(f);
    return 1;
}

void chargerRelationsLigne(Utilisateur *racine, const char *line, int type)
{
    char buf[LINE_BUF];
    strncpy(buf, line, LINE_BUF - 1);
    buf[LINE_BUF - 1] = '\0';

    char *p = strchr(buf, ':');
    if (!p)
        return;
    *p = '\0';
    int owner_id = atoi(buf);

    Utilisateur *u = chercher(racine, owner_id);
    if (!u)
        return;

    char *tok = strtok(p + 1, " \t\r\n");
    while (tok)
    {
        int friend_id = atoi(tok);
        if (friend_id > 0)
        {
            if (type == 0)
            {
                ajouterAmi(racine, u, friend_id);
            }
            else
            {
                ajouterAbonnement(u, friend_id);
            }
        }
        tok = strtok(NULL, " \t\r\n");
    }
}

int chargerAmis(Utilisateur *racine, const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
        return 0;

    char line[LINE_BUF];
    while (fgets(line, sizeof(line), f))
    {
        char *s = line;
        while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n')
            s++;
        if (*s == '\0')
            continue;
        chargerRelationsLigne(racine, line, 0);
    }
    fclose(f);
    return 1;
}

int chargerAbonnements(Utilisateur *racine, const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
        return 0;

    char line[LINE_BUF];
    while (fgets(line, sizeof(line), f))
    {
        char *s = line;
        while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n')
            s++;
        if (*s == '\0')
            continue;
        chargerRelationsLigne(racine, line, 1);
    }
    fclose(f);
    return 1;
}

void sauvegarderPublications_rec(Utilisateur *racine, FILE *f)
{
    if (!racine)
        return;
    sauvegarderPublications_rec(racine->gauche, f);

    Publication *p = racine->publications;
    while (p)
    {
        char tmp[MAX_CONTENT];
        strncpy(tmp, p->contenu, MAX_CONTENT);
        tmp[MAX_CONTENT - 1] = '\0';
        for (int i = 0; tmp[i]; ++i)
            if (tmp[i] == '\n')
                tmp[i] = ' ';
        fprintf(f, "%d:%s\n", racine->id, tmp);
        p = p->suivant;
    }

    sauvegarderPublications_rec(racine->droit, f);
}

int sauvegarderPublications(Utilisateur *racine, const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f)
    {
        perror("Erreur ouverture fichier publications");
        return 0;
    }
    sauvegarderPublications_rec(racine, f);
    fclose(f);
    return 1;
}

int chargerPublications(Utilisateur *racine, const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
        return 0;

    char line[LINE_BUF];
    while (fgets(line, sizeof(line), f))
    {
        char *p = strchr(line, ':');
        if (!p)
            continue;
        *p = '\0';
        int id = atoi(line);
        char *contenu = p + 1;
        contenu[strcspn(contenu, "\n")] = '\0';

        Utilisateur *u = chercher(racine, id);
        if (u)
        {
            publier(u, contenu);
        }
    }
    fclose(f);
    return 1;
}

void sauvegarderTout(Utilisateur *racine)
{
    printf("\n💾 Sauvegarde en cours...\n");
    sauvegarderUtilisateurs(racine, "utilisateurs.dat");
    sauvegarderAmis(racine, "amis.txt");
    sauvegarderAbonnements(racine, "abonnements.txt");
    sauvegarderPublications(racine, "publications.txt");
    printf("✓ Données sauvegardées\n\n");
}

void chargerTout(Utilisateur **racine)
{
    printf("\n📂 Chargement des données...\n");
    if (chargerUtilisateurs(racine, "utilisateurs.dat"))
    {
        printf("✓ Utilisateurs chargés\n");
        chargerAmis(*racine, "amis.txt");
        printf("✓ Amis chargés (si présents)\n");
        chargerAbonnements(*racine, "abonnements.txt");
        printf("✓ Abonnements chargés (si présents)\n");
        chargerPublications(*racine, "publications.txt");
        printf("✓ Publications chargées (si présents)\n");

        int maxID = trouverMaxID(*racine);
        prochainID = maxID + 1;
        printf("✓ Prochain ID initialisé à %d\n", prochainID);
    }
    else
    {
        printf("ℹ Aucune donnée existante\n");
    }
    printf("\n");
}

void menuTimeline(Utilisateur *racine)
{
    int id;
    afficherUtilisateurs(racine);
    printf("ID utilisateur : ");
    if (scanf("%d", &id) != 1)
    {
        while (getchar() != '\n')
            ;
        return;
    }
    getchar();
    Utilisateur *u = chercher(racine, id);
    if (!u)
    {
        printf("✗ Utilisateur introuvable\n");
        return;
    }
    Timeline *t = construireTimeline(u, racine);
    afficherTimeline(t, racine);
    libererTimeline(t);
}

void menuRecommandations(Utilisateur *racine)
{
    int id;
    afficherUtilisateurs(racine);
    printf("Votre ID : ");
    if (scanf("%d", &id) != 1)
    {
        while (getchar() != '\n')
            ;
        return;
    }
    getchar();
    Utilisateur *u = chercher(racine, id);
    if (!u)
    {
        printf("✗ Utilisateur introuvable\n");
        return;
    }
    printf("\n╔═══════════════ RECOMMANDATIONS ═══════════════╗\n");
    recommander(u, racine);
    printf("╚════════════════════════════════════════════════╝\n\n");
}

void menuPublier(Utilisateur *racine)
{
    int id;
    char txt[MAX_CONTENT];
    afficherUtilisateurs(racine);
    printf("Votre ID : ");
    if (scanf("%d", &id) != 1)
    {
        while (getchar() != '\n')
            ;
        return;
    }
    getchar();
    Utilisateur *u = chercher(racine, id);
    if (!u)
    {
        printf("✗ Utilisateur introuvable\n");
        return;
    }
    printf("Contenu : ");
    if (!fgets(txt, MAX_CONTENT, stdin))
        return;
    txt[strcspn(txt, "\n")] = '\0';
    publier(u, txt);
}

void menuRelations(Utilisateur *racine)
{
    int id1, id2, choix;
    printf("\n1. Ajouter ami\n2. Ajouter abonnement\n3. Retour\nChoix : ");
    if (scanf("%d", &choix) != 1)
    {
        while (getchar() != '\n')
            ;
        return;
    }
    if (choix == 3)
    {
        while (getchar() != '\n')
            ;
        return;
    }
    afficherUtilisateurs(racine);
    printf("Votre ID : ");
    if (scanf("%d", &id1) != 1)
    {
        while (getchar() != '\n')
            ;
        return;
    }
    Utilisateur *u = chercher(racine, id1);
    if (!u)
    {
        printf("✗ Utilisateur introuvable\n");
        while (getchar() != '\n')
            ;
        return;
    }
    printf("ID cible : ");
    if (scanf("%d", &id2) != 1)
    {
        while (getchar() != '\n')
            ;
        return;
    }
    Utilisateur *cible = chercher(racine, id2);
    if (!cible)
    {
        printf("✗ Cible introuvable\n");
        while (getchar() != '\n')
            ;
        return;
    }
    if (choix == 1)
        ajouterAmi(racine, u, id2);
    else if (choix == 2)
        ajouterAbonnement(u, id2);
    while (getchar() != '\n')
        ;
}

int main()
{
    Utilisateur *racine = NULL;
    int choix, id;
    char nom[MAX_NAME], email[MAX_EMAIL];

    printf("╔═══════════════════════════════════════════╗\n");
    printf("║          RÉSEAU SOCIAL - FLY              ║\n");
    printf("╚═══════════════════════════════════════════╝\n\n");
    chargerTout(&racine);

    do
    {
        printf("\n========== MENU ==========\n");
        printf("1. Ajouter utilisateur\n");
        printf("2. Rechercher utilisateur\n");
        printf("3. Supprimer utilisateur\n");
        printf("4. Afficher utilisateurs\n");
        printf("5. Gérer relations\n");
        printf("6. Publier\n");
        printf("7. Timeline\n");
        printf("8. Recommandations\n");
        printf("0. Quitter\n");
        printf("==========================\n");
        printf("Prochain ID : %d\n", prochainID);
        printf("Choix : ");
        if (scanf("%d", &choix) != 1)
        {
            while (getchar() != '\n')
                ;
            continue;
        }
        getchar();

        switch (choix)
        {
        case 1:
            printf("Nom : ");
            if (!fgets(nom, MAX_NAME, stdin))
                break;
            nom[strcspn(nom, "\n")] = '\0';
            printf("Email : ");
            if (!fgets(email, MAX_EMAIL, stdin))
                break;
            email[strcspn(email, "\n")] = '\0';
            racine = inserer(racine, prochainID++, nom, email);
            break;
        case 2:
            printf("ID : ");
            if (scanf("%d", &id) != 1)
            {
                while (getchar() != '\n')
                    ;
                break;
            }
            getchar();
            {
                Utilisateur *res = chercher(racine, id);
                if (res)
                    printf("✓ Trouvé : %s (%s)\n", res->nom, res->email);
                else
                    printf("✗ Introuvable\n");
            }
            break;
        case 3:
            printf("ID : ");
            if (scanf("%d", &id) != 1)
            {
                while (getchar() != '\n')
                    ;
                break;
            }
            getchar();
            racine = supprimer(racine, id);
            break;
        case 4:
            afficherUtilisateurs(racine);
            break;
        case 5:
            menuRelations(racine);
            break;
        case 6:
            menuPublier(racine);
            break;
        case 7:
            menuTimeline(racine);
            break;
        case 8:
            menuRecommandations(racine);
            break;
        case 0:
            sauvegarderTout(racine);
            libererArbre(racine);
            printf("Au revoir !\n");
            break;
        default:
            printf("✗ Choix invalide\n");
        }
    } while (choix != 0);

    return 0;
}