# Projet Informatique Pre-ing 2 Groupe MEF1-K

Application en langage C permettant d'analyser et d'interroger une base de données historique d'accidents de la route au format CSV sur la période **2005–2024**, à travers trois modes de traitement exploitant différentes structures de données (tableaux statiques, listes chaînées et arbres AVL).

---

## Fonctionnalités et modes d'exécution

Le programme prend en argument le mode d'analyse souhaité ainsi que le chemin vers le fichier de données `.csv` :

* **`YEAR_DATA`** : Affiche le bilan statistique d'une année donnée (nombre total d'accidents, indemnes, tués, blessés graves et blessés légers) à partir d'un tableau indexé par année.
* **`AGE_DATA`** : Analyse la répartition par âge des personnes impliquées dans les accidents à l'aide d'une liste chaînée triée. Ce mode propose des filtres par genre et par type d'usager (conducteurs, passagers et piétons), ainsi que trois types de graphiques : répartition simple, pyramide des âges et comparaison des types d'usagers. L'utilisateur peut choisir une précision âge par âge ou par tranches de 5 ou 10 ans.
* **`CRASH_DATA`** : Permet de rechercher instantanément un accident précis à partir de son année et de son numéro de collision, puis affiche le détail des véhicules impliqués (motif du trajet) et de leurs occupants (sexe, âge, gravité des blessures). Les données sont stockées dans un **arbre AVL** (clé composite `année * 10^8 + id_collision`), chaque nœud pointant vers une liste chaînée de véhicules, contenant elle-même une liste chaînée de victimes.

---

## Architecture du projet

```text
.
├── src/
│   ├── main.c
│   ├── annee_data.c / .h
│   ├── age_data.c / .h
│   ├── crash_data.c / .h
│   ├── affichage_crash.c
│   ├── commun.c / .h
│   └── Makefile
├── README.md
├── Projet_Crash_Tech_v1.0.pdf
└── Rapport de projet info MEF1-K.pdf
```
Prérequis et compilation
Prérequis
 * Compilateur GCC
 * Utilitaire Make
 * Terminal compatible avec les séquences de couleurs ANSI (Linux, macOS, WSL ou Windows Terminal)
Compiler le projet
À la racine du dépôt, exécutez simplement :
```bash
cd src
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
./exec YEAR_DATA fichier.csv

# Analyser les données par âge
./exec AGE_DATA fichier.csv

# Rechercher un accident précis dans l'arbre AVL
./exec CRASH_DATA fichier.csv
```
Format attendu du fichier CSV
Le fichier source doit comporter une ligne d'en-tête suivie des enregistrements séparés par des points-virgules (;) selon la structure suivante :
```text
annee;id_collision;id_vehicule;localisation;type_usager;severite;genre;annee_naissance;motif_trajet
```
Quentin BLAISE, Gabriel REVERSEAU, Elliot MEUNIER

Projet réalisé dans le cadre du cursus Pré-Ingénieur 2 à CY Tech.


