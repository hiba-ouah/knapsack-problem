#include "knapsack.h"
#include <algorithm>

using namespace std;

Result lowestWeightGreedy(vector<Item> items, double capacity) {

    Result result;
    result.numberOfItems = static_cast<int>(items.size());
    result.capacity = capacity;

    // On trie les articles par POIDS CROISSANT (le plus léger en premier)
    // → stratégie du glouton : prendre les articles les plus légers d'abord

    sort(items.begin(), items.end(),
         [](const Item& a, const Item& b) {
             if (a.weight == b.weight)
                 return a.index < b.index;   // Départage par index si même poids

             return a.weight < b.weight;     // Poids croissant
         });

    double remainingCapacity = capacity;   // Capacité restante dans le sac

    // On parcourt les articles triés et on les prend tant qu'il reste de la place
    for (const Item& item : items) {

        if (remainingCapacity <= 0)
            break;                          // Sac plein → on arrête

        if (item.weight <= 0)
            continue;                       // Article invalide → on l'ignore

        // On prend soit tout l'article (1.0), soit la fraction qui rentre encore
        double fraction = min(1.0, remainingCapacity / item.weight);

        double weightTaken = fraction * item.weight;   // Poids réellement pris
        double valueObtained = fraction * item.value;  // Valeur réellement gagnée

        // On enregistre l'article choisi
        result.selectedItems.push_back({
            item.index,
            fraction,
            valueObtained
        });

        result.totalWeight += weightTaken;   // On cumule le poids
        result.maxValue += valueObtained;    // On cumule la valeur

        remainingCapacity -= weightTaken;    // On réduit la capacité restante
    }

    result.status = "COMPLETED";

    // Ce glouton (par poids) ne garantit PAS l'optimum
    result.optimality = "NOT GUARANTEED";

    return result;
}