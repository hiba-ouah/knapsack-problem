#include "knapsack.h"
#include <vector>
#include <algorithm>

using namespace std;

// Fonction récursive avec mémoïsation (top-down)
// Calcule la valeur max avec les i premiers articles et une capacité donnée

int knapsackTopDown(
    const vector<Item>& items,
    int i,
    int capacity,
    vector<vector<int>>& memo
) {
    // Cas de base : plus d'articles ou plus de capacité → valeur 0

    if (i == 0 || capacity <= 0)
        return 0;

    // Si déjà calculé, on retourne le résultat mémorisé (évite de recalculer)

    if (memo[i][capacity] != -1)
        return memo[i][capacity];

    // Cas 1 : on NE prend PAS l'article i

    int exclude = knapsackTopDown(items, i - 1, capacity, memo);

    int include = 0;

    // Cas 2 : on PREND l'article i (seulement s'il rentre dans la capacité)

    if (items[i - 1].weight <= capacity) {
        include = items[i - 1].value +
            knapsackTopDown(
                items, i - 1,
                capacity - items[i - 1].weight, memo
            );
    }

    // On garde le meilleur des deux cas et on le mémorise
    
    memo[i][capacity] = max(include, exclude);

    return memo[i][capacity];
}

Result solveTopDown(const vector<Item>& items, int capacity) {

    int n = static_cast<int>(items.size());

    Result result;
    result.numberOfItems = n;
    result.capacity = capacity;

    // Protection mémoire : si la table est trop grande, on abandonne
    if (capacity < 0 ||
        static_cast<long long>(n + 1) * (capacity + 1) > 5000000) {

        result.status = "SKIPPED (DP table too large)";
        return result;
    }

    // Table de mémoïsation initialisée à -1 (case non calculée)
    vector<vector<int>> memo(
        n + 1,
        vector<int>(capacity + 1, -1)
    );

    // Calcul de la valeur maximale
    result.maxValue = knapsackTopDown(items, n, capacity, memo);

    // Reconstruction de la solution : on remonte la table pour retrouver les articles choisis
    int w = capacity;

    for (int i = n; i > 0; i--) {

        // Si la valeur change entre (i, w) et (i-1, w), alors l'article i a été pris
        if (knapsackTopDown(items, i, w, memo) !=
            knapsackTopDown(items, i - 1, w, memo)) {

            result.selectedItems.push_back({
                items[i - 1].index,
                1.0,
                static_cast<double>(items[i - 1].value)
            });

            result.totalWeight += items[i - 1].weight;
            w -= items[i - 1].weight;   // On réduit la capacité restante
        }
    }

    // On remet les articles dans l'ordre d'origine
    reverse(result.selectedItems.begin(), result.selectedItems.end());

    result.status = "COMPLETED";
    result.optimality = "YES (dynamic programming)";

    return result;
}