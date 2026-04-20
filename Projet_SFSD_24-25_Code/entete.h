#ifndef MODELE_H_INCLUDED
#define MODELE_H_INCLUDED
#include <stdio.h>

#define max_caractere 30  /// Nombre maximum de caractères qu'un bloc peut contenir

/// Structure de l'entête du fichier TOVC
typedef struct Header {
    int adresse_dernier_bloc;            // Adresse du dernier bloc du fichier
    int position_libre_dernier_bloc;    // Position libre dans le dernier bloc (coordonnée i)
    int nombre_char_inserer;            // Nombre total de caractères insérés dans le fichier
    int nombre_char_supprimer;          // Nombre total de caractères supprimés ; si > 50%, réorganisation nécessaire
} Header;

/// Structure représentant un bloc de données
typedef struct Tbloc {
    char tableau[max_caractere + 1];  /// Tableau de caractères contenant les données du bloc (+1 pour le caractère nul)
} Tbloc;

/// Structure représentant un fichier de type TOVC
typedef struct TOVC {
    FILE *f;          // Pointeur vers le fichier physique
    Header entete;    // Entête contenant les métadonnées du fichier
} TOVC;

/// Structure du semi-enregistrement
typedef char Buffer[max_caractere + 1];  /// Buffer temporaire pour stocker une chaîne de caractères

/// Structure représentant un enregistrement dans le fichier TOVC
typedef struct Enregistrement {
    int cle;                     // Clé de l'enregistrement (3 caractères)
    int supprimer;               // Booléen indiquant si l'enregistrement est supprimé (1 caractère)
    char info[max_caractere - 6]; // Informations associées (taille totale = max_caractere)
} Enregistrement;

/// Prototypes des fonctions pour manipuler le fichier TOVC

/// Accès à l'entête du fichier
int Retourn_Header(TOVC *fichier, int i); // Retourne la caractéristique i de l'entête du fichier TOVC
void affectation_Header(TOVC *fichier, int i, int val); // Met à jour la caractéristique i de l'entête

/// Gestion du fichier TOVC
TOVC* Ouvrir(char nom_fichier[30], char mode_ouverture); // Ouvre un fichier et retourne un pointeur de type TOVC
void Fermer(TOVC *fichier); // Ferme le fichier et libère les ressources

/// Opérations de lecture/écriture sur les blocs
void Ecriredir(TOVC *fichier, int i, Tbloc buf); // Écrit le bloc buf à la position i du fichier TOVC
void Liredir(TOVC *fichier, int i, Tbloc *buf); // Lit le bloc à la position i dans le fichier TOVC
void Allouer_bloc(TOVC *fichier); // Alloue un nouveau bloc dans le fichier TOVC

/// Fonctions utilitaires pour manipuler les chaînes de caractères
void num_to_chaine(int num, int max, char *s); // Convertit un entier en chaîne de caractères
void copier_chaine(char *s, int i, int max, char *r); // Copie une chaîne à partir de la position i
void couper_chaine(char *s, int i, int max); // Coupe une chaîne à partir de la position i

/// Transformation entre buffer et enregistrement
void buffer_to_enregistrement(Buffer se, Enregistrement *en); // Convertit un buffer en enregistrement
void enregistrement_to_buffer(Enregistrement en, Buffer se); // Convertit un enregistrement en buffer

/// Récupération de buffers depuis le fichier
void recupere_buffer(TOVC *fichier, int *i, int *j, Buffer se); // Récupère un enregistrement et le place dans un buffer

/// Fonctions d'affichage pour debug et analyse
void Affichage_fichier(TOVC *fichier); // Affiche le contenu du fichier TOVC
void Affichage_Header(TOVC *fichier); // Affiche les caractéristiques de l'entête
void Affichage_bloc(TOVC *fichier); // Affiche les blocs du fichier
void Affichage_chevauchement(TOVC *fichier); // Affiche les enregistrements en chevauchement

/// Fonctions de manipulation du fichier TOVC
void Recherche_TOVC(TOVC *fichier, int cle, int *i, int *j, int *trouv); // Recherche un enregistrement par sa clé
void Suppression_logique(TOVC *fichier, int cle); // Effectue une suppression logique d'un enregistrement
void Suppression_physique(TOVC *fichier, int cle); // Effectue une suppression physique d'un enregistrement
void inserer_dans_position(TOVC *fichier, int *i, int *j, Buffer SE); // Insère un buffer à une position spécifique
void insertion_TOVC(TOVC *fichier, Enregistrement E); // Insère un enregistrement dans le fichier
void reorganisation_TOVC(TOVC *fichier, char *nouveau_fichier); // Réorganise le fichier TOVC

#endif /// MODELE_H_INCLUDED
