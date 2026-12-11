# Projet Informatique Pre-ing 2 Groupe MEF1-K

Application en langage C permettant d'analyser et d'interroger une base de données historique d'accidents de la route au format CSV sur la période **2005–2024**, à travers trois modes de traitement exploitant différentes structures de données (tableaux statiques, listes chaînées et arbres AVL).

---

## Fonctionnalités et modes d'exécution

Le programme prend en argument le mode d'analyse souhaité ainsi que le chemin vers le fichier de données `.csv` :

* **`YEAR_DATA`** : Affiche le bilan statistique d'une année donnée (nombre total d'accidents, indemnes, tués, blessés graves et blessés légers) à partir d'un tableau indexé par année.
* **`AGE_DATA`** : Analyse la répartition des victimes selon leur tranche d'âge à l'aide d'une liste chaînée.
* **`CRASH_DATA`** : Permet de rechercher instantanément un accident précis à partir de son année et de son numéro de collision, puis affiche le détail des véhicules impliqués (motif du trajet) et de leurs occupants (sexe, âge, gravité des blessures). Les données sont stockées dans un **arbre AVL** (clé composite `année * 10^8 + id_collision`), chaque nœud pointant vers une liste chaînée de véhicules, contenant elle-même une liste chaînée de victimes.

---

## Architecture du projet

```text
.
├── main.c               # Point d'entrée, gestion des arguments et des menus
├── annee_data.c / .h    # Traitement statistique par année (mode YEAR_DATA)
├── age_data.c / .h      # Traitement par âge des victimes (mode AGE_DATA)
├── crash_data.c / .h    # Construction, équilibrage et libération de l'AVL (mode CRASH_DATA)
├── affichage_crash.c    # Recherche et affichage formaté dans l'AVL
├── vide_buffer.c / .h   # Fonctions utilitaires de nettoyage de l'entrée standard
└── Makefile             # Automatisation de la compilation séparée
```
Prérequis et compilation
Prérequis
 * Compilateur GCC
 * Utilitaire Make
 * Terminal compatible avec les séquences de couleurs ANSI (Linux, macOS, WSL ou Windows Terminal)
Compiler le projet
À la racine du dépôt, exécutez simplement :
```bash
make
```

Cette commande compile séparément chaque module en fichiers objets (.o) et génère l'exécutable exec.
Nettoyer les fichiers de compilation
Pour supprimer les fichiers objets et l'exécutable :
```bash
make clean
```
Utilisation
Lancez l'exécutable en précisant le mode et le fichier .csv en arguments :
```bash
./exec <MODE> <chemin/vers/fichier.csv>
```
Exemples
```bash
# Consulter les statistiques d'une année
./exec YEAR_DATA data/accidents.csv

# Analyser les données par âge
./exec AGE_DATA data/accidents.csv

# Rechercher un accident précis dans l'arbre AVL
./exec CRASH_DATA data/accidents.csv
```
Format attendu du fichier CSV
Le fichier source doit comporter une ligne d'en-tête suivie des enregistrements séparés par des points-virgules (;) selon la structure suivante :
```text
annee;id_collision;id_vehicule;...;type_usager;severite;genre;annee_naissance;motif_trajet
```
Quentin BLAISE, Gabriel REVERSEAU, Elliot MEUNIER
Projet réalisé dans le cadre du cursus Pré-Ingénieur 2 à CY Tech.


