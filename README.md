# Simulateur de Mémoire Virtuelle Paginée

Simulateur en C illustrant le fonctionnement de la pagination et la gestion des défauts de page selon trois algorithmes de remplacement classiques : **FIFO**, **LRU** et **Seconde Chance (SCC)**.

Projet réalisé dans le cadre d'un TP de Systèmes d'Exploitation (TP4 - Exercice 2).

## Fonctionnalités

- Simulation d'une table des pages et d'une table des cadres mémoire
- Détection des défauts de page (page fault)
- Trois algorithmes de remplacement de page :
  - **FIFO** (First In, First Out)
  - **LRU** (Least Recently Used)
  - **SCC** (Seconde Chance / Clock)
- Affichage de l'état des cadres mémoire après chaque référence
- Comptage total des défauts de page par algorithme
- Possibilité d'exécuter les trois algorithmes à la suite sur la même chaîne de références, pour comparer leurs performances

## Compilation

bash
gcc -o pagination pagination.c

Le programme demande successivement :

1. Le nombre de pages logiques
2. Le nombre de cadres physiques disponibles
3. Le nombre de références mémoire à simuler
4. La chaîne de références (suite d'entiers représentant les numéros de page appelées)
5. L'algorithme à utiliser : `0` = FIFO, `1` = LRU, `2` = SCC, `3` = Tous
 
Le programme affiche alors, pour chaque algorithme, l'état des cadres après chaque référence ainsi que le nombre total de défauts de page.



Default(p)` | Vérifie si la page `p` provoque un défaut (absente de la mémoire) |
Libre() | Cherche un cadre libre disponible |
SwapIn / `SwapOut` | Charge / décharge une page en mémoire |
FIFO() | Sélectionne la page à remplacer selon FIFO |
LRU() | Sélectionne la page la moins récemment utilisée |
SCC() | Sélectionne une page à remplacer selon l'algorithme de la seconde chance |
simuler() | Exécute la simulation complète pour un algorithme donné |


Réalisé par Ahmed BENDAHA et  dans le cadre du module Systèmes d'Exploitation.

## Licence

Ce projet est publié à titre pédagogique, libre d'utilisation et de modification.