
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entete.h"
#include "fonctions.c"
#define MAX_NOM 30

int main()
{
  system("title Manipulation fichiers TOVC"); // Renomme le titre de la fenêtre du terminal
  //------------------------------------------------------------------------------------------------------------------

  // Déclarations des variables :
  TOVC * fichier;              // Pointeur pour le fichier TOVC ;
  Enregistrement en;           // Structure pour un enregistrement ;
  char nom_fichier[MAX_NOM];        // Tableau pour stocker le nom du fichier ;
  int i, cmpt, j, cle, trouv;     // Variables pour les opérations sur le fichier ;
  char choix1, choix2;          // Variables pour les choix des utilisateurs ;
  //------------------------------------------------------------------------------------------------------------------

MENU_EXTERNE :
  system("cls");  // Nettoie l'écran pour afficher le menu principal
  //------------------------------------------------------------------------------------------------------------------
  // Affichage du menu principal de l'utilisateur
  printf("=====================================================================\n");
  printf("                     *** MENU PRINCIPAL ***\n");
  printf("=====================================================================\n\n");
  printf(" a) -> Nouveau fichier.\n");
  printf(" b) -> Ancien fichier.\n");
  printf(" z) -> Sortir du programme.\n");
  printf("\n\nVeuillez choisir entre a, b, z (en minuscule) : ");

  scanf("%c", &choix1);  // Récupère le choix de l'utilisateur
  fflush(stdin); // Vide le tampon d'entrée
  //------------------------------------------------------------------------------------------------------------------
  switch(choix1)
    {
    case 'z' : // Fin du programme
    //------------------------------------------------------------------------------------------------------------------
    {
      goto FIN; // Aller vers la fin du programme
    }
    case 'a' : // Nouveau fichier
    //------------------------------------------------------------------------------------------------------------------
    {
      // Demande à l'utilisateur le nom du fichier à créer
      do{
      system("cls");
      printf("=====================================================================\n");
      printf("                     *** NOUVEAU FICHIER ***\n");
      printf("=====================================================================\n\n");
      printf(" Saisissez le nom du fichier : ");
      scanf("%s", nom_fichier);
      fflush(stdin); // Vide le tampon d'entrée
      }while(strlen(nom_fichier) > 29); // Vérifie que le nom du fichier ne dépasse pas 29 caractères

      // Ouvre un nouveau fichier (mode "N")
      fichier = Ouvrir(nom_fichier,'N'); // Ouverture d'un fichier en mode "N" pour nouveau
      if (fichier->f == NULL) {system("pause"); goto MENU_EXTERNE;} // Si l'ouverture échoue, retourne au menu
      else {goto MENU_INTERNE;} // Retour au menu interne pour manipulation du fichier
      //------------------------------------------------------------------------------------------------------------------

MENU_INTERNE :
      // Affiche les options de manipulation du fichier
      //------------------------------------------------------------------------------------------------------------------
      printf("\n\n a) -> Inserer des elements dans le fichier.\n");
      printf(" b) -> Rechercher un element dans le fichier.\n");
      printf(" c) -> Suppression logique d'un element dans le fichier.\n");
      printf(" d) -> Suppression physique d'un element dans le fichier.\n");
      printf(" e) -> Affichage.\n");
      printf(" f) -> Reorganisation du fichier.\n");
      printf(" z) -> Retour au menu principal.\n");

      printf("\n\n Veuillez choisir entre a, b, c, d, e, f, z (en minuscule) : ");
      scanf("%c", &choix2);  // Récupère le choix de l'utilisateur pour manipuler le fichier
      fflush(stdin); // Vide le tampon d'entrée
      //------------------------------------------------------------------------------------------------------------------

      switch(choix2)
        {
        case 'z' : // Retour au menu principal
        //------------------------------------------------------------------------------------------------------------------
        {
          Fermer(fichier);  // Ferme le fichier
          goto MENU_EXTERNE;  // Retour au menu principal
        }
        case 'a' : // Insertion d'enregistrements
        //------------------------------------------------------------------------------------------------------------------
        {
          int nb_insertions ;
          do{
          system("cls");
          printf("=====================================================================\n");
          printf("                     *** INSERTION ***\n");
          printf("=====================================================================\n\n");

          printf(" Entrez le nombre d'enregistrements a inserer : ");
          scanf("%d", &nb_insertions); // Demande le nombre d'enregistrements à insérer
          }while(nb_insertions < 0); // Vérifie que le nombre d'insertions est valide

          // Boucle pour insérer plusieurs enregistrements
          for (cmpt=0; cmpt<nb_insertions; cmpt++)
            {
              do{
              sprintf(en.info, "%s", "");

              printf("\n n%c%d : cle = ", 248, cmpt);  // Affiche le numéro de l'enregistrement (248 == '°')
              scanf("%d", &(en.cle));  // Demande à l'utilisateur la clé de l'enregistrement
              }while((en.cle < 0) || (en.cle > 999)); // Vérifie la validité de la clé
              //------------------------------------------------------------------------------------------------------------------
              do{
              printf("       info = ");
              scanf("%s",en.info);  // Demande l'information à insérer
              fflush(stdin);  // Vide le tampon
              }while((strlen(en.info) > 23)); // Vérifie la validité de l'information
              //------------------------------------------------------------------------------------------------------------------
              en.supprimer = 0;  // L'enregistrement n'est pas marqué pour suppression
              insertion_TOVC(fichier, en); // Insère l'enregistrement dans le fichier
              //------------------------------------------------------------------------------------------------------------------
            }
          printf("\n");
          system("pause");
          system("cls");
          goto MENU_INTERNE;  // Retour au menu interne
        }
        case 'b' : // Recherche d'une clé dans le fichier
        //------------------------------------------------------------------------------------------------------------------
        {
          do {
          system("cls");
          printf("=====================================================================\n");
          printf("                     *** RECHERCHE ***\n");
          printf("=====================================================================\n\n");
          printf("Entrez la valeur de la cle a rechercher : ");
          scanf("%d", &cle); // Demande à l'utilisateur la clé à rechercher
          }while((cle < 0) || (cle > 999)); // Vérifie la validité de la clé
          //------------------------------------------------------------------------------------------------------------------
          Recherche_TOVC(fichier, cle, &i, &j, &trouv);  // Recherche dans le fichier
          //------------------------------------------------------------------------------------------------------------------
          if (trouv)
            {
              // Si trouvé, affiche l'emplacement
              printf("\nResultat de la recherche :\nBloc n%c%d, position : n%c%d.\n", 248, i, 248, j);
              fflush(stdin);
            }
          else
            {
              // Si non trouvé, affiche un message d'erreur
              printf("Resultat de la recherche:\nLa cle %d ne se trouve pas dans le fichier !\n",cle);
              fflush(stdin);
            }

          printf("\n");
          system("pause");
          system("cls");
          goto MENU_INTERNE;  // Retour au menu interne
        }
        case 'c' : // Suppression logique d'une clé
        //------------------------------------------------------------------------------------------------------------------
        {
          do{
          system("cls");
          printf("=====================================================================\n");
          printf("                     *** SUPPRESSION LOGIQUE ***\n");
          printf("=====================================================================\n\n");
          printf("Entrez la valeur de la cle a suprimer (suppression logique) : ");
          scanf("%d", &cle); // Demande à l'utilisateur la clé à supprimer
          }while((cle < 0) || (cle > 999)); // Vérifie la validité de la clé
          //------------------------------------------------------------------------------------------------------------------
          Suppression_logique(fichier, cle);  // Effectue la suppression logique
          //------------------------------------------------------------------------------------------------------------------
          fflush(stdin);

          printf("\n");
          system("pause");
          system("cls");
          goto MENU_INTERNE;  // Retour au menu interne
        }
        case 'd' : // Suppression physique d'une clé
        //------------------------------------------------------------------------------------------------------------------
        {
          do {
          system("cls");
          printf("=====================================================================\n");
          printf("                     *** SUPPRESSION PHYSIQUE ***\n");
          printf("=====================================================================\n\n");
          printf("Entrez la valeur de la cle a suprimer (suppression physique) : ");
          scanf("%d", &cle); // Demande à l'utilisateur la clé à supprimer
          }while((cle < 0) || (cle > 999)); // Vérifie la validité de la clé
          //------------------------------------------------------------------------------------------------------------------
          Suppression_physique(fichier, cle);  // Effectue la suppression physique
          //------------------------------------------------------------------------------------------------------------------
          fflush(stdin);
          printf("\n");
          system("pause");
          system("cls");
          goto MENU_INTERNE;  // Retour au menu interne
        }
        case 'e' : // Affichage du contenu du fichier
        //------------------------------------------------------------------------------------------------------------------
        {
          system("cls");
          printf("=====================================================================\n");
          printf("                     *** AFFICHAGE ***\n");
          printf("=====================================================================\n\n");
          Affichage_Header(fichier);  // Affiche l'entête du fichier
          Affichage_fichier(fichier);  // Affiche le contenu du fichier
          Affichage_bloc(fichier);  // Affiche les blocs du fichier
          Affichage_chevauchement(fichier);  // Affiche les chevauchements dans le fichier

          printf("\n");
          system("pause");
          system("cls");
          goto MENU_INTERNE;  // Retour au menu interne
        }
        case 'f' : // Réorganisation du fichier
        //------------------------------------------------------------------------------------------------------------------
        {
          system("cls");
          printf("=====================================================================\n");
          printf("                     *** REORGANISATION ***\n");
          printf("=====================================================================\n\n");

          // Récupère le nombre d'éléments ins
          int cmpt1 = Retourn_Header(fichier, 4);  // Récupération du nombre d'éléments insérés
          float cmpt2 = Retourn_Header(fichier, 3); // Récupération du nombre d'éléments supprimés
          char nom_nouveau_fichier[MAX_NOM + 4]; // 4 est pour "_reo" (le suffixe ajouté au nom du fichier)

          sprintf(nom_nouveau_fichier, "%s_reo.bin", nom_fichier); // Création du nom du fichier réorganisé

          printf("Voici le Ratio de réorganisation : %.2f\n", cmpt2/cmpt1);  // Affiche le ratio de réorganisation

          if (cmpt1/cmpt2 >= 0.5)  // Si le ratio atteint ou dépasse 0.5, on réorganise
           {
               reorganisation_TOVC(fichier, nom_nouveau_fichier);  // Effectue la réorganisation du fichier
           }
           else
           {
              printf("Le fichier n'a pas besoin d'etre reorganisé !\n");  // Si le ratio est trop bas, aucune réorganisation
           }

          printf("\n");
          system("pause");
          system("cls");
          goto MENU_INTERNE;  // Retour au menu interne
        }

        default :  // Si le choix de l'utilisateur n'est pas valide
        {
          goto MENU_INTERNE;  // Retour au menu interne
        }
        }
    }
    case 'b' : // Ouverture d'un fichier existant
    //------------------------------------------------------------------------------------------------------------------
    {
      do {
      system("cls");
      printf("=====================================================================\n");
      printf("                     *** ANCIEN FICHIER ***\n");
      printf("=====================================================================\n\n");
      printf(" Saisissez le nom du fichier : ");
      scanf("%s", nom_fichier);
      fflush(stdin); // Vide le tampon d'entrée
      } while(strlen(nom_fichier) > 29);  // Vérifie la taille du nom du fichier

      fichier = Ouvrir(nom_fichier, 'A'); // Ouvre le fichier existant (mode "A" pour ancien)

      if (fichier->f == NULL)
      {
        system("pause");
        goto MENU_EXTERNE;  // Si le fichier ne peut être ouvert, retourne au menu principal
      }
      else
      {
        goto MENU_INTERNE;  // Si l'ouverture réussie, retourne au menu interne pour manipulation du fichier
      }
    }
    default : // Si l'entrée de l'utilisateur est invalide
    {
      goto MENU_EXTERNE;  // Retourne au menu principal
    }
  }

FIN : return 0;  // Fin du programme
//------------------------------------------------------------------------------------------------------------------
}
