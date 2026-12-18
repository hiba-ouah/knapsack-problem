/*
 * ============================================================
 *  FICHIER : knapsack.h
 * ============================================================
 *
 *  POURQUOI CE FICHIER ?

 *  Ce fichier est le "plan commun" du projet. Il regroupe :
 *    1. Les STRUCTURES (Item, Selection, Result) utilisées partout.
 *    2. Les DÉCLARATIONS (prototypes) de toutes les fonctions.
 *
 *  Sans ce fichier, chaque fichier .cpp (BFS, DFS, greedy, DP...)
 *  devrait recopier ces définitions → code dupliqué, erreurs,
 *  maintenance difficile.
 *
 *  Avec ce fichier, chaque .cpp fait simplement :
 *      #include "knapsack.h"
 *  et connaît automatiquement tous les types et toutes les
 *  fonctions disponibles dans le projet.
 *
 *  C'est le "contrat" entre tous les fichiers du projet.
 * ============================================================
 */

#ifndef KNAPSACK_H
#define KNAPSACK_H

#include <vector>
#include <string>

// ==================== STRUCTURES ====================

// Un article du sac à dos
struct Item {
    int index;    // Numéro de l'article
    int weight;   // Poids de l'article
    int value;    // Valeur de l'article
};

// Un article choisi dans la solution (avec sa fraction)
struct Selection {
    int index;           // Numéro de l'article choisi
    double fraction;     // Quantité prise (1.0 = tout, <1.0 = fraction)
    double valueTaken;   // Valeur gagnée par cet article
};

// Le résultat final renvoyé par chaque algorithme
struct Result {
    int numberOfItems = 0;                    
    double capacity = 0;                     
    double totalWeight = 0;                   
    double maxValue = 0;                      
    double executionTimeMs = 0;                // Temps d'exécution (en ms)
    std::vector<Selection> selectedItems;      // Liste des articles choisis
    std::string status = "NOT RUN";            // Statut : COMPLETED / SKIPPED / TIMEOUT...
    std::string optimality = "NOT VERIFIED";   // Optimalité : YES / NOT VERIFIED...
};

// ==================== ALGORITHMES EXACTS ====================

// --- Versions originales (sans limite de temps) ---

Result recursiveDFS(const std::vector<Item>& items, int i, int capacity);
Result iterativeDFS(const std::vector<Item>& items, int capacity);
Result knapsackBFS(const std::vector<Item>& items, int capacity);

// --- Nouvelles versions avec limite de temps (timeout) ---

Result recursiveDFSWithTimeout(
    const std::vector<Item>& items,
    int capacity,
    int timeLimitSeconds
);

Result iterativeDFSWithTimeout(
    const std::vector<Item>& items,
    int capacity,
    int timeLimitSeconds
);

Result knapsackBFSWithTimeout(
    const std::vector<Item>& items,
    int capacity,
    int timeLimitSeconds
);

// --- Programmation dynamique ---

// Version bottom-up : remplit une table de bas en haut
Result knapsackBottomUp(
    const std::vector<Item>& items,
    int capacity,
    std::vector<std::vector<int>>& dp
);

// Version top-down : récursive avec mémoïsation
Result solveTopDown(
    const std::vector<Item>& items,
    int capacity
);

// ==================== ALGORITHMES GLOUTONS (GREEDY) ====================

// Glouton : prendre les articles par valeur décroissante
Result highestValueGreedy(std::vector<Item> items, double capacity);

// Glouton : prendre les articles par poids croissant
Result lowestWeightGreedy(std::vector<Item> items, double capacity);

// Glouton : prendre les articles par ratio valeur/poids décroissant
Result highestRatioGreedy(std::vector<Item> items, double capacity);

// Valeur optimale de référence pour le knapsack fractionnaire
double fractionalOptimalValue(std::vector<Item> items, double capacity);

#endif