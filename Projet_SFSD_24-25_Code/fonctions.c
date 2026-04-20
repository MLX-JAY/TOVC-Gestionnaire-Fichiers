#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entete.h"

/// Entete : retourne la caracteristique i du fichier TOVC -----------------------------------------------------------------------------
int Retourn_Header(TOVC * fichier, int i)
{
    if (i == 1) { return(fichier->entete.adresse_dernier_bloc); }  /// Adresse du dernier bloc
    else if (i == 2) { return(fichier->entete.position_libre_dernier_bloc); }  /// Position libre dans le dernier bloc
    else if (i == 3) { return(fichier->entete.nombre_char_inserer); }  /// Nombre de caractères inseres
    else { return(fichier->entete.nombre_char_supprimer); }  /// Nombre de caractères supprimes
}
///-------------------------------------------------------------------------------------------------------------------------------------

/// Aff-Entete : permet d'affecter val à la caracteristique i choisie ------------------------------------------------------------------
void affectation_Header(TOVC * fichier, int i, int val)
{
    if (i == 1) { fichier->entete.adresse_dernier_bloc = val; }  /// Affecte la nouvelle adresse du dernier bloc
    else if (i == 2) { fichier->entete.position_libre_dernier_bloc = val; }  /// Met à jour la position libre
    else if (i == 3) { fichier->entete.nombre_char_inserer = val; }  /// Met à jour le nombre de caractères inseres
    else { fichier->entete.nombre_char_supprimer = val; }  /// Met à jour le nombre de caractères supprimes
}
///-------------------------------------------------------------------------------------------------------------------------------------

/// permet d'ouvrir un fichier en renvoyant un pointeur de type TOVC
TOVC * Ouvrir(char nom_fichier[30], char mode_ouverture)
{
    // Alloue de la mémoire pour un fichier de type TOVC, qui contient le pointeur vers le fichier et l'entête.
    TOVC * fichier = malloc(sizeof(TOVC));

    // Si on ouvre en mode "Nouveau" (création d'un fichier neuf)
    if (mode_ouverture == 'N')
    {
        // Ouvre un fichier en mode binaire pour écriture (wb+) ; crée un fichier si il n'existe pas.
        fichier->f = fopen(nom_fichier, "wb+");

        // Si le fichier est ouvert avec succès
        if (fichier->f != NULL)
        {
            // Affiche un message indiquant que l'ouverture en mode "Nouveau" a réussi.
            printf("Ouverture du fichier en mode nouveau reussie.\n\n");

            // Initialisation de l'entête du fichier. Ce sont des valeurs par défaut pour un fichier tout juste créé.
            fichier->entete.adresse_dernier_bloc = 0;  // L'adresse du dernier bloc est initialement 0.
            fichier->entete.position_libre_dernier_bloc = 0;  // La position libre dans le dernier bloc est aussi à 0.
            fichier->entete.nombre_char_inserer = 0;  // Aucun caractère inséré au départ.
            fichier->entete.nombre_char_supprimer = 0;  // Aucun caractère supprimé au départ.

            // Positionne le curseur au début du fichier après sa création.
            rewind(fichier->f);

            // Écrit l'entête dans le fichier, en s'assurant que l'entête est bien au début du fichier.
            fwrite(&(fichier->entete), sizeof(Header), 1, fichier->f);
        }
        else
        {
            // Si l'ouverture du fichier a échoué (par exemple si le fichier ne peut pas être créé)
            printf("Erreur lors de la creation du fichier.\n");
        }
    }
    // Si on ouvre en mode "Ancien" (lecture/écriture sur un fichier existant)
    else
    {
        if (mode_ouverture == 'A')
        {
            // Ouvre un fichier existant en mode binaire pour lecture/écriture (rb+).
            fichier->f = fopen(nom_fichier, "rb+");

            // Si le fichier est ouvert avec succès
            if (fichier->f != NULL)
            {
                // Affiche un message indiquant que l'ouverture en mode "Ancien" a réussi.
                printf("Ouverture du fichier en mode ancien reussie.\n");

                // Positionne le curseur au début du fichier pour lire l'entête.
                rewind(fichier->f);

                // Lit l'entête du fichier et le charge dans la structure `fichier->entete`.
                fread(&(fichier->entete), sizeof(Header), 1, fichier->f);

                // Affiche les données de l'entête à l'utilisateur pour vérification.
                Affichage_Header(fichier);
            }
            else
            {
                // Si le fichier ne peut pas être trouvé ou ouvert (par exemple si le fichier n'existe pas)
                printf("Erreur : fichier introuvable ou inaccessible.\n");
            }
        }
    }

    // Remarque : `rewind(fichier->f)` était commenté mais peut être utilisé pour repositionner le curseur si nécessaire.

    // Retourne le pointeur vers le fichier ouvert. Ce pointeur contient l'accès au fichier ainsi que son entête.
    return(fichier);
}


/// permet de fermer un fichier de type TOVC -------------------------------------------------------------------------------------------
void Fermer(TOVC * fichier)
{
    fseek(fichier->f, 0, SEEK_SET);  /// Positionne au debut pour sauvegarder l'entête
    fwrite(&(fichier->entete), sizeof(Header), 1, fichier->f);  /// Sauvegarde l'entête dans le fichier
    fclose(fichier->f);  /// Ferme le fichier
    free(fichier);  /// Libère la memoire allouee
}
///-------------------------------------------------------------------------------------------------------------------------------------

/// Ecrit un bloc dans le fichier TOVC -----------------------------------------------------------------------------
void Ecriredir(TOVC * fichier, int i, Tbloc buf)
{
    // Se positionne au debut du i-ème bloc dans le fichier, puis ecrit le bloc dans le fichier
    // fseek permet de buf deplacer à la position souhaitee dans le fichier
    // sizeof(Header) permet de sauter l'entête et sizeof(Tbloc)*(i-1) permet d'atteindre le i-ème bloc
    fseek(fichier->f, sizeof(Header) + (sizeof(Tbloc) * (i - 1)), SEEK_SET);

    // fwrite ecrit le contenu de 'buf' (un bloc) dans le fichier
    // 'sizeof(Tbloc)' definit la taille du bloc à ecrire
    fwrite(&buf, sizeof(Tbloc), 1, fichier->f);
}
/// -----------------------------------------------------------------------------------------------------------------


/// Permet de lire le i-ème bloc du fichier TOVC et de le stocker dans 'buf' ---------------------------------------------------
void Liredir(TOVC * fichier, int i, Tbloc * buf)
{
    // Se positionne au debut du i-ème bloc dans le fichier
    // fseek buf deplace à la position correcte en tenant compte de l'entête (Header) et des blocs precedents
    fseek(fichier->f, sizeof(Header) + (sizeof(Tbloc) * (i - 1)), SEEK_SET);

    // fread lit le bloc à la position actuelle et le stocke dans 'buf'
    // 'sizeof(Tbloc)' indique la taille du bloc à lire
    fread(buf, sizeof(Tbloc), 1, fichier->f);
}
/// -----------------------------------------------------------------------------------------------------------------


/// Permet d'allouer un nouveau bloc et de mettre à jour l'entête du fichier ---------------------------------------------------
void Allouer_bloc(TOVC * fichier)
{
    // Augmente le nombre de blocs alloues dans l'entête du fichier en incrementant la valeur du champ correspondant
    // affectation_Entete permet de modifier l'entête du fichier avec la nouvelle valeur
    affectation_Header(fichier, 1, Retourn_Header(fichier, 1) + 1);  // Mise à jour du nombre de blocs alloues
}
/// -----------------------------------------------------------------------------------------------------------------
/* elle nous permet de transformer un entier "num" en une tampon de caractere "s" de longueur "max" ,la difference est comblee par des zeros */
void num_to_chaine(int num, int max, char * s)
{
    char string_num[4]; /// on sait deja que l'int num est sur 3 positions

    sprintf(string_num,"%d",num);

    int j = max - strlen(string_num) ;
    sprintf(s,"%s",""); // initialisation de notre tampon "s"
    while (j > 0) {sprintf(s,"%s0",s);j--;} // remplire notre s avec des 0 ex: si j = 4 on aura a la fin de la boucle s == "0000"
    sprintf(s,"%s%s",s,string_num); // rajouter le numero stocke auparavant dans "string_num" à notre tampon finale "s"

}
///-------------------------------------------------------------------------------------------------------------------------------------

// Permet de copier d'une tampon "s" de la position "i" vers une tampon r de longueur "max"
void copier_chaine(char * s, int i, int max, char * r)
{
   /// if (i < 0 ) i = 0 ;
   sprintf(r,"%s",""); // Initialisation de la tampon resultat "r"
   while (i< (int)strlen(s) && max>0)  // i < taille de "s" et que nous avons pas encore atteint le maximum de "r"
   {
       sprintf(r,"%s%c",r,s[i]); // r <-- r + s[i]
       i ++ ;
       max -- ;
   }
}
///-------------------------------------------------------------------------------------------------------------------------------------

// permet de supprimer une partie de la tampon s de longueur max à partir de la position i

void couper_chaine(char * s, int i, int max){
   char left[max_caractere+1]; // partie apres la sous-tampon supprimee
   char right[max_caractere+1]; // partie avant la sous-tampon supprimee

   copier_chaine(s,0,i,right); // copier la premiere partie vers right
   copier_chaine(s,i+max,strlen(s),left); // copier la deuxième partie vers right

   sprintf(s,"%s%s",right,left); // concatener les deux chaines sans la sous-tampon qui buf trouve entre i et i+max
}


// Cette fonction convertit un buffer (donnees brutes lues d’un fichier) en une structure Enregistrement.
void buffer_to_enregistrement(Buffer buf, Enregistrement * en)
{
    char tampon[max_caractere+1]; // Tampon temporaire pour manipuler les chaînes

    // Extraction de la cle
    sprintf(tampon, "%s", ""); // Initialise la chaîne temporaire
    copier_chaine(buf, 3, 3, tampon); // Copie 3 caractères (indice 3 à 5) pour obtenir la cle
    en->cle = atoi(tampon); // Convertit la cle en entier

    // Extraction du booleen "supprimer"
    sprintf(tampon, "%c", buf[6]); // Copie le caractère à l'indice 6
    en->supprimer = atoi(tampon); // Convertit ce caractère en entier

    // Extraction de l'information
    copier_chaine(buf, 7, strlen(buf) - 7, en->info); // Copie les caractères à partir de l'indice 7 jusqu'à la fin du buffer
}

// Cette fonction transforme un Enregistrement en une chaîne (buffer) structuree, prête à être stockee dans un fichier.
void enregistrement_to_buffer(Enregistrement en, Buffer se)
{
    char tampon[4]; // Tampon temporaire pour les conversions numeriques en chaîne
    int taille = strlen(en.info); // Longueur de l'information dans l'enregistrement

    sprintf(se, "%s", ""); // Initialise le buffer

    // ecriture de la taille de l'info dans le buffer
    num_to_chaine(taille, 3, tampon); // Convertit la taille (entier) en une chaîne de 3 caractères
    sprintf(se, "%s%s", se, tampon); // Ajoute cette chaîne au buffer

    // ecriture de la cle dans le buffer
    num_to_chaine(en.cle, 3, tampon); // Convertit la cle en une chaîne de 3 caractères
    sprintf(se, "%s%s", se, tampon); // Ajoute cette chaîne au buffer

    // ecriture du booleen "supprimer"
    num_to_chaine(en.supprimer, 1, tampon); // Convertit le booleen en une chaîne d'un seul caractère
    sprintf(se, "%s%s", se, tampon); // Ajoute cette chaîne au buffer

    // ecriture de l'information
    sprintf(se, "%s%s", se, en.info); // Ajoute directement l'information au buffer
}


// Cette fonction recupère un buffer depuis un fichier de type TOVC et le place dans la variable se.
// Elle s'occupe egalement de gerer les transitions entre blocs.
void recupere_buffer(TOVC * fichier, int * i, int * j, Buffer buf)
{
    Tbloc buf_bloc; // Tampon temporaire pour stocker un bloc lu
    char taille[4]; // Tampon pour stocker la taille de l'information (en tant que chaîne)
    int cmpt; // Variable d'iteration

    sprintf(taille, "%s", ""); // Initialise la chaîne pour la taille
    sprintf(buf, "%s", ""); // Initialise le buffer final
    Liredir(fichier, (*i), &buf_bloc); // Lit le bloc `i` dans le tampon `buf`

    // Recuperation de la taille de l'information (3 caractères)
    for (cmpt = 0; cmpt < 3; cmpt++)
    {
        if ((*j) < max_caractere) // Si l'indice `j` est encore dans les limites du bloc actuel
        {
            sprintf(taille, "%s%c", taille, buf_bloc.tableau[*j]); // Ajoute le caractère à la taille
            sprintf(buf, "%s%c", buf, buf_bloc.tableau[*j]); // Ajoute egalement au buffer
            (*j)++;
        }
        else // Si on depasse le bloc courant
        {
            (*i)++; // Passe au bloc suivant
            Liredir(fichier, (*i), &buf_bloc); // Lit le bloc suivant
            sprintf(taille, "%s%c", taille, buf_bloc.tableau[0]); // Ajoute le premier caractère du nouveau bloc
            sprintf(buf, "%s%c", buf, buf_bloc.tableau[0]); // Ajoute au buffer
            (*j) = 1; // Reinitialise `j` pour le nouveau bloc
        }
    }

    // Recuperation de la cle, du booleen et de l'information dans le buffer
    for (cmpt = 0; cmpt < (atoi(taille) + 4); cmpt++) // Lit la cle (3), le booleen (1), et l'information (taille dynamique)
    {
        if ((*j) < max_caractere) // Si dans les limites du bloc
        {
            sprintf(buf, "%s%c", buf, buf_bloc.tableau[*j]);
            (*j)++;
        }
        else // Si on change de bloc
        {
            (*i)++;
            Liredir(fichier, (*i), &buf_bloc); // Lit le bloc suivant
            sprintf(buf, "%s%c", buf, buf_bloc.tableau[0]); // Ajoute le premier caractère du nouveau bloc
            (*j) = 1; // Reinitialise `j`
        }
    }
}

void Affichage_fichier(TOVC * fichier)
{
    int i = 1;  // Numero de bloc courant, commence à 1
    int j = 0;  // Position courante dans le bloc, commence à 0
    Enregistrement buf;  // Variable pour stocker un enregistrement
    Buffer buf_bloc;  // Buffer temporaire pour stocker le contenu du bloc
    char taille[4];  // Tableau pour stocker la taille de la cle sous forme de chaîne de caractères

    printf("\n\n Les enregistrements --------------------------------------------------\n\n");

    // Boucle sur tous les blocs du fichier, en s'appuyant sur la valeur retournee par Retourn_Header
    while (i <= Retourn_Header(fichier, 1)) // Retourn_Header(fichier, 1) donne le nombre total de blocs
    {
        // Recupère le contenu du buffer correspondant au bloc courant
        recupere_buffer(fichier, &i, &j, buf_bloc);

        // Transforme le contenu du buffer en un enregistrement structure
        buffer_to_enregistrement(buf_bloc, &buf);

        // Convertit la cle de l'enregistrement en une chaîne de caractères
        num_to_chaine(buf.cle, 3, taille);

        // Affiche l'enregistrement, y compris la cle, l'indicateur de suppression et les informations associees
        printf("  %s | %d | %s\n", taille, buf.supprimer, buf.info);

        // Verifie si on a atteint la fin du fichier en comparant la position actuelle
        // avec les valeurs retournees par Retourn_Header(fichier, 1) et Retourn_Header(fichier, 2)
        if ((i == Retourn_Header(fichier, 1)) && (j == Retourn_Header(fichier, 2)))
            break;  // Sort de la boucle si on atteint la fin
    }
}

/// Affiche les caracteristiques principales du fichier TOVC
void Affichage_Header(TOVC * fichier)
{
    // Titre pour la section d'affichage des caracteristiques
    printf("\n L'entete du fichier ----------------------------------------------------\n\n");

    // Affiche l'adresse du dernier bloc utilise dans le fichier
    printf("1) Adresse dernier bloc : %d\n", Retourn_Header(fichier, 1));

    // Affiche la position libre dans le dernier bloc
    // Cela indique à quel point le dernier bloc est rempli
    printf("2) Position libre dernier bloc : %d\n", Retourn_Header(fichier, 2));

    // Affiche le nombre total de caractères inseres dans le fichier
    // Cela inclut les caractères toujours presents dans les blocs
    printf("3) Nombre caracteres inseres : %d\n", Retourn_Header(fichier, 3));

    // Affiche le nombre total de caractères supprimes logiquement
    // Cela correspond aux caractères marques comme supprimes mais non encore nettoyes physiquement
    printf("4) Nombre caracteres supprimes : %d\n", Retourn_Header(fichier, 4));
}


/// Affiche le contenu textuel de chaque bloc dans un fichier TOVC.
void Affichage_bloc(TOVC * fichier)
{
    Tbloc buf;  // Structure pour stocker temporairement le contenu d'un bloc
    int i;      // Indice du bloc courant

    printf("\n\nLe contenu des blocs ----------------------------------------------------\n");

    // Verifie si le fichier contient au moins un bloc en consultant l'entête du fichier
    if (Retourn_Header(fichier, 1) > 0)
    {
        // Parcourt chaque bloc du fichier en utilisant son indice
        for (i = 1; i <= Retourn_Header(fichier, 1); i++)
        {
            // Lit le contenu du bloc `i` à partir du fichier
            Liredir(fichier, i, &buf);

            // Affiche le contenu du bloc sous forme de chaîne de caractères
            // Le caractère `ø` (code 248) est utilise pour indiquer le numero du bloc
            printf("Le contenu du bloc n%c%d : %s\n", 248, i, buf.tableau);
        }
    }
    else
    {
        // Si le fichier ne contient aucun bloc, affiche un message informatif
        printf("Le fichier est vide ou ne contient aucun bloc !\n");
    }
}





///-------------------------------------------------------------------------------------------------------------------------------------
/// Affiche les enregistrements en chevauchement entre deux blocs dans un fichier TOVC.
/// Un chevauchement se produit lorsqu'un enregistrement commence dans un bloc mais se termine dans un autre.
void Affichage_chevauchement(TOVC * fichier)
{
    int i = 1;   // Bloc courant à analyser
    int i1 = 1;  // Bloc de comparaison où se termine le chevauchement
    int j = 0;   // Position courante dans le bloc `i`
    int j1 = 0;  // Position courante dans le bloc `i1`

    Enregistrement en; // Structure pour representer un enregistrement
    Buffer buf;        // Tampon pour stocker temporairement un enregistrement
    char taille[4];    // Chaîne pour stocker la taille de l'enregistrement (convertie depuis un entier)

    printf("\n\nLes chevauchements ----------------------------------------------------\n\n");

    // Parcourt les blocs du fichier
    while (i <= Retourn_Header(fichier, 1))
    {
        // Recupère un enregistrement à partir du buffer dans le bloc de comparaison (`i1`)
        recupere_buffer(fichier, &i1, &j1, buf);

        // Verifie si le bloc de comparaison (`i1`) est different du bloc courant (`i`)
        // Cela signifie qu'il y a un chevauchement
        if (i1 != i)
        {
            // Convertit le tampon en un enregistrement structure (`en`)
            buffer_to_enregistrement(buf, &en);

            // Convertit la cle de l'enregistrement en chaîne de caractères
            num_to_chaine(en.cle, 3, taille);

            // Affiche les informations de l'enregistrement si celui-ci n'est pas marque comme supprime
            if (en.supprimer == 0)
            {
                printf("Entre bloc %d et %d : %s | %d | %s  \n", i, i1, taille, en.supprimer, en.info);
            }

            // Si la position actuelle (`j1`) correspond à la fin du bloc,
            // passe au bloc suivant pour continuer l'analyse
            if (j1 == max_caractere)
            {
                i1++;
                j1 = 0; // Reinitialise la position au debut du nouveau bloc
            }

            // Met à jour les indices `i` et `j` pour le prochain tour de boucle
            i = i1;
            j = j1;
        }

        // Condition d'arrêt : si on atteint la dernière position du dernier bloc, on termine l'affichage
        if ((i == Retourn_Header(fichier, 1)) && (j == Retourn_Header(fichier, 2)))
            break;
    }
}


///-------------------------------------------------------------------------------------------------------------------------------------
/// Fonction de recherche dans un fichier TOVC.
/// Permet de localiser la position (i, j) d'un enregistrement ayant une cle donnee.
/// Elle retourne egalement un indicateur `trouv` qui est egal à 1 si la cle est trouvee, 0 sinon.

void Recherche_TOVC(TOVC * fichier, int cle, int * i, int * j, int * trouv) {
    // Initialisation des variables de recherche.
    (*trouv) = 0; // Indicateur de trouvaille (0 = cle non trouvee, 1 = cle trouvee).
    (*i) = 1;     // Indice de bloc initial (on commence à partir du premier bloc).
    (*j) = 0;     // Indice de position initial (premier caractère du premier bloc).

    int i1 = 1, j1 = 0; // Variables pour parcourir les blocs (i1 = bloc courant, j1 = position courante).

    Buffer buf;         // Tampon pour stocker temporairement les enregistrements extraits.
    Enregistrement en;  // Structure pour representer un enregistrement complet (avec cle et statut de suppression).

    // Verifie si le fichier contient au moins un enregistrement (entête > 0).
    if (Retourn_Header(fichier, 1) > 0) {
        sprintf(buf, "%s", ""); // Initialisation du tampon `buf` (vide).

        // Boucle de parcours des enregistrements jusqu'à trouver la cle ou atteindre la fin du fichier.
        while (!(*trouv) && (*i) <= Retourn_Header(fichier, 1)) {
            // Recupère l'enregistrement courant à partir de la position `(i1, j1)`.
            recupere_buffer(fichier, &i1, &j1, buf);

            // Convertit le tampon `buf` en une structure d'enregistrement complète (`en`).
            buffer_to_enregistrement(buf, &en);

            // Condition d'arrêt si la cle recherchee est trouvee ou si elle depasse la cle courante.
            // On s'arrête aussi si l'enregistrement est logiquement supprime (champ `supprimer`).
            if (!en.supprimer && en.cle >= cle) break;

            // Met à jour les indices `(i, j)` pour suivre la progression dans le fichier.
            if (!(*trouv)) {
                (*i) = i1; // Copie l'indice de bloc courant.
                (*j) = j1; // Copie la position courante dans le bloc.
            }

            // Verifie si la fin du fichier est atteinte sans trouver la cle.
            if (((*i) == Retourn_Header(fichier, 1)) && (*j) == Retourn_Header(fichier, 2)) break;
        }

        // Verifie si la cle trouvee correspond à la cle recherchee et que l'enregistrement n'est pas supprime.
        if ((!en.supprimer) && (en.cle == cle)) {
            (*trouv) = 1; // Met l'indicateur `trouv` à 1 pour signaler que la cle a ete trouvee.
        }
    }
}


///-------------------------------------------------------------------------------------------------------------------------------------
/// Permet la suppression logique d'un enregistrement identifie par sa cle dans un fichier TOVC.
/// La suppression logique consiste à marquer l'enregistrement comme "supprime" sans le retirer physiquement.

void Suppression_logique(TOVC * fichier, int cle) {
    Tbloc buf_bloc;        // Structure tampon pour lire et ecrire les blocs du fichier
    int i, j, trouv, k;    // Variables pour indices (i, j), etat de recherche (trouv), et boucle (k)
    char taille[4];        // Tableau pour stocker la taille de l'enregistrement (3 caractères)

    // Recherche de la cle dans le fichier TOVC. Renvoie ses indices (i, j) et un flag `trouv` (1 si trouve, 0 sinon).
    Recherche_TOVC(fichier, cle, &i, &j, &trouv);

    if (trouv) { // Si l'enregistrement correspondant à la cle est trouve :
        // Charge le bloc contenant l'enregistrement à supprimer dans le tampon.
        Liredir(fichier, i, &buf_bloc);

        // Initialise le tableau `taille` à une chaîne vide.
        sprintf(taille, "%s", "");

        // Boucle pour extraire les 3 premiers caractères de l'enregistrement qui correspondent à sa taille.
        for (k = 0; k < 3; k++) {
            if (j < max_caractere) {
                // Ajoute le caractère courant à la chaîne `taille` et avance l'indice `j`.
                sprintf(taille, "%s%c", taille, buf_bloc.tableau[j]);
                j++;
            } else {
                // Si la fin du bloc est atteinte, passe au bloc suivant.
                i++;
                Liredir(fichier, i, &buf_bloc);
                // Ajoute le premier caractère du nouveau bloc à `taille`.
                sprintf(taille, "%s%c", taille, buf_bloc.tableau[0]);
                j = 1; // Reinitialise `j` à la position suivante dans le nouveau bloc.
            }
        }

        // Marque l'enregistrement comme supprime en modifiant son champ "supprimer".
        if (j + 3 < max_caractere) {
            // Si le champ "supprimer" se trouve dans le même bloc, le marque directement.
            buf_bloc.tableau[j + 3] = '1'; // '1' indique que l'enregistrement est supprime.
            Ecriredir(fichier, i, buf_bloc); // ecrit le bloc mis à jour dans le fichier.
        } else {
            // Si le champ "supprimer" deborde dans le bloc suivant :
            Liredir(fichier, i + 1, &buf_bloc); // Lit le bloc suivant.
            buf_bloc.tableau[(j + 3) % max_caractere] = '1'; // Utilise le modulo pour gerer le decalage.
            Ecriredir(fichier, i + 1, buf_bloc); // ecrit le bloc mis à jour.
        }

        // Met à jour l'entête pour refleter l'espace occupe par les enregistrements supprimes.
        affectation_Header(fichier, 4, Retourn_Header(fichier, 4) + atoi(taille) + 7);

        // Affiche un message de confirmation.
        printf("Suppression logique deroulee avec succès !\n");
    }
    else {
        // Si la cle n'a pas ete trouvee dans le fichier, affiche un message d'erreur.
        printf("La cle n'existe pas dans le fichier !\n");
    }
}


///-------------------------------------------------------------------------------------------------------------------------------------
/// Permet la suppression physique d'un enregistrement identifie par sa cle dans un fichier TOVC.
/// Les enregistrements suivants sont decales pour combler l'espace libere.

void Suppression_physique(TOVC * fichier, int cle) {
    int i, j, i1, j1, trouv, arret = 0;  // Variables pour indices, statut de recherche, et contrôle de boucle.
    char taille[4];                     // Pour stocker la taille de l'enregistrement à supprimer.
    Buffer buf;                         // Tampon pour lire les blocs.
    Tbloc buf_bloc;                     // Structure pour manipuler un bloc.

    // Recherche de la cle dans le fichier, retourne ses indices `i` et `j` et un flag `trouv`.
    Recherche_TOVC(fichier, cle, &i, &j, &trouv);

    if (trouv) { // Si la cle est trouvee.
        i1 = i;
        j1 = j;

        // Recupère l'enregistrement complet à supprimer à partir des indices `i1` et `j1`.
        recupere_buffer(fichier, &i1, &j1, buf);

        // Recupère la taille de l'enregistrement à partir des 3 premiers caractères.
        copier_chaine(buf, 0, 3, taille);

        // Boucle pour decaler les enregistrements suivants dans les blocs afin de combler l'espace libere.
        while (!arret) {
            // Recupère le contenu du bloc à partir des indices actuels.
            recupere_buffer(fichier, &i1, &j1, buf);

            char partie1[max_caractere]; // Partie avant la position `j`.
            char partie2[max_caractere]; // Partie après la position `j`.

            // Copie la partie avant la position `j` (qui sera maintenue).
            copier_chaine(buf, 0, max_caractere - j, partie1);

            // Copie la partie après `partie1` (qui sera decalee).
            copier_chaine(buf, strlen(partie1), strlen(buf), partie2);

            // Charge le bloc `i` dans le tampon `buf_bloc`.
            Liredir(fichier, i, &buf_bloc);

            // Supprime la partie à partir de l'indice `j` dans le bloc.
            buf_bloc.tableau[j] = '\0';

            // Concatène `partie1` dans le tampon pour combler l'espace libere.
            sprintf(buf_bloc.tableau, "%s%s", buf_bloc.tableau, partie1);

            // ecrit le tampon mis à jour dans le fichier.
            Ecriredir(fichier, i, buf_bloc);

            // Met à jour l'indice `j` pour tenir compte du deplacement.
            j += strlen(partie1);

            // Si `partie2` contient encore des donnees, les decaler dans le bloc suivant.
            if (strlen(partie2) != 0) {
                i = i1;              // Passe au bloc suivant.
                j = strlen(partie2); // Longueur restante à decaler.

                // Charge le bloc suivant dans le tampon.
                Liredir(fichier, i, &buf_bloc);

                // Decale `partie2` au debut du bloc suivant.
                for (int k = 0; k < j; k++) {
                    buf_bloc.tableau[k] = partie2[k];
                }

                // ecrit le tampon modifie dans le fichier.
                Ecriredir(fichier, i, buf_bloc);
            }

            // Arrête la boucle si on atteint la fin du fichier.
            if ((i1 >= Retourn_Header(fichier, 1)) && (j1 >= Retourn_Header(fichier, 2))) {
                arret = 1;
            }
        }

        // Mise à jour des metadonnees du fichier (entête) après la suppression.
        affectation_Header(fichier, 1, i);   // Met à jour l'indice du dernier bloc.
        affectation_Header(fichier, 2, j);   // Met à jour l'indice de la fin du dernier enregistrement.
        affectation_Header(fichier, 3, Retourn_Header(fichier, 3) - (atoi(taille) + 7)); // Met à jour la taille totale du fichier.

        // Affiche un message de confirmation.
        printf("Suppression logique deroulee avec succès !\n");
    }
    else {
        // Si la cle n'existe pas, affiche un message d'erreur.
        printf("La cle n'existe pas dans le fichier !\n");
    }
}


/// Permet d'inserer une chaîne de caractères (SE) dans le bloc `i` à la position `j`.
/// Fonction recursive qui gère le deplacement des donnees dans les blocs pour permettre l'insertion.
/// Les donnees excedentaires sont decalees dans les blocs suivants si necessaire.

void inserer_dans_position(TOVC *fichier, int *i, int *j, Buffer buf) {
    Tbloc buf_bloc;               // Structure representant un bloc dans le fichier.
    Buffer left, right, SI;       // Buffers intermediaires :
                                  // - `left` : Partie de `buf` qui peut être inseree dans le bloc actuel.
                                  // - `right` : Partie restante à inserer dans les blocs suivants.
                                  // - `SI` : Partie du bloc actuel qui doit être decalee pour permettre l'insertion.

    // Verifie si l'indice du bloc actuel `(*i)` est inferieur ou egal au nombre de blocs dans le fichier.
    if ((*i) <= Retourn_Header(fichier, 1)) {
        // Initialise les buffers à des chaînes vides.
        sprintf(buf_bloc.tableau, "%s", "");
        sprintf(right, "%s", "");
        sprintf(SI, "%s", "");

        // Lecture du contenu du bloc `i` dans `buf_bloc`.
        Liredir(fichier, (*i), &buf_bloc);

        // Copie dans `left` le nombre maximal de caractères de `buf` pouvant être inseres dans le bloc actuel.
        copier_chaine(buf, 0, max_caractere - (*j), left);

        // Copie dans `right` le reste de la chaîne `buf` qui ne peut pas être insere dans le bloc actuel.
        copier_chaine(buf, strlen(left), strlen(buf) - strlen(left), right);

        // Copie dans `SI` la partie du bloc `buf_bloc.tableau` qui doit être decalee pour permettre l'insertion.
        copier_chaine(buf_bloc.tableau, (*j), max_caractere - (*j), SI);

        // Prepare `right` en y ajoutant la partie decalee `SI` pour l'insertion dans les blocs suivants.
        sprintf(right, "%s%s", right, SI);

        // Insère `left` dans le bloc actuel à la position `(*j)`.
        buf_bloc.tableau[(*j)] = '\0'; // Coupe le contenu du bloc à la position d'insertion.
        sprintf(buf_bloc.tableau, "%s%s", buf_bloc.tableau, left);

        // Met à jour la position d'insertion `(*j)` après l'insertion de `left`.
        (*j) = (*j) + strlen(left);

        // ecrit le contenu modifie du bloc dans le fichier.
        Ecriredir(fichier, (*i), buf_bloc);

        // Si c'est le dernier bloc du fichier, met à jour le header avec la nouvelle position de fin.
        if ((*i) == Retourn_Header(fichier, 1)) {
            affectation_Header(fichier, 2, *j);
        }

        // Si `right` contient encore des donnees à inserer, effectue une insertion dans le bloc suivant.
        if (strlen(right) != 0) {
            // Si la position depasse la capacite maximale du bloc, passe au bloc suivant.
            if (*j >= max_caractere) {
                (*i)++;               // Passe au bloc suivant.
                (*j) = (*j) % max_caractere; // Reinitialise la position `j` dans le nouveau bloc.
            }

            // Appelle recursivement la fonction pour inserer `right` dans les blocs suivants.
            inserer_dans_position(fichier, i, j, right);
        }
    }
    else {
        // Si le bloc courant depasse la taille actuelle du fichier, alloue un nouveau bloc.
        Allouer_bloc(fichier);

        // Prepare un nouveau bloc avec le contenu restant dans `buf`.
        sprintf(buf_bloc.tableau, "%s", buf);

        // Met à jour la position d'insertion dans le nouveau bloc.
        (*j) = strlen(buf);

        // Met à jour le header pour refleter la nouvelle fin du fichier.
        affectation_Header(fichier, 2, *j);

        // ecrit le nouveau bloc dans le fichier.
        Ecriredir(fichier, (*i), buf_bloc);
    }
}

/// Insertion d'un enregistrement dans le fichier TOVC ---------------------------------------------------------
void insertion_TOVC(TOVC *fichier, Enregistrement en)
{
    int i, j, trouv;
    Buffer buf;

    // Recherche de l'enregistrement dans le fichier, en utilisant la cle 'E.cle'
    Recherche_TOVC(fichier, en.cle, &i, &j, &trouv);

    // Si l'enregistrement n'est pas dejà present (trouv == 0), on procède à l'insertion
    if (!trouv)
    {
        // Transformation de l'enregistrement en buffer pour l'insertion dans le fichier
        enregistrement_to_buffer(en, buf);

        // Insertion du buffer dans la position correcte du fichier
        inserer_dans_position(fichier, &i, &j, buf);

        // Mise à jour de l'entête pour refleter le nombre total de caractères inseres
        affectation_Header(fichier, 3, Retourn_Header(fichier, 3) + strlen(buf));
    }
}
/// ----------------------------------------------------------------------------------------------------------------


/// Reorganisation du fichier TOVC en eliminant les enregistrements supprimes ----------------------------------------
void reorganisation_TOVC(TOVC *fichier, char *nouveau_fichier)
{
    int i = 1,i1 = 1;
    int j = 0,j1 = 0;
    Buffer buf;
    Enregistrement en;

    // Ouverture d'un nouveau fichier pour y inserer les enregistrements valides
    TOVC *nouveau = Ouvrir(nouveau_fichier, 'N');  // Creation du nouveau fichier

    // Parcours des enregistrements dans le fichier original
    while (i <= Retourn_Header(fichier, 1))
    {
        sprintf(buf, "%s", "");  // Initialisation de la variable buf à une chaîne vide pour eviter des erreurs
        recupere_buffer(fichier, &i, &j, buf);  // Recuperation du buffer du fichier original
        buffer_to_enregistrement(buf, &en);  // Conversion du buffer en un enregistrement structure

        // Si l'enregistrement n'a pas ete marque comme supprime (en.supprimer == 0)
        if (en.supprimer == 0)
        {
            // Insertion de l'enregistrement dans le nouveau fichier
            inserer_dans_position(nouveau, &i1, &j1, buf);

            // Mise à jour de l'entête du nouveau fichier avec le nombre de caractères inseres
            affectation_Header(nouveau, 3, Retourn_Header(nouveau, 3) + strlen(buf));
        }

        // Condition de sortie de la boucle : on atteint la fin du fichier
        if ((i == Retourn_Header(fichier, 1)) && j == Retourn_Header(fichier, 2)) break;
    }

    // Affichage de l'entête et des enregistrements du nouveau fichier
    Affichage_Header(nouveau);
    Affichage_fichier(nouveau);
    Fermer(nouveau);

    // Fermeture du nouveau fichier
}
/// --------------------------------------------------------------------------------------------------------------------
