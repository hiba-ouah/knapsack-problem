#include "knapsack.h"
#include <algorithm>

using namespace std;

// Fractional Knapsack: choose items by descending value.
Result highestValueGreedy(vector<Item> items, double capacity) {

    Result result;
    result.numberOfItems = static_cast<int>(items.size());
    result.capacity = capacity;

    // Remove invalid weights
    // On supprime les articles dont le poids est <= 0 (invalides)
    items.erase(
        remove_if(items.begin(), items.end(),
                  [](const Item& item) {
                      return item.weight <= 0;
                  }),
        items.end()
    );

    // Sort by descending value
    // On trie les articles par valeur décroissante (le plus valuable en premier)

    sort(items.begin(), items.end(),
         [](const Item& a, const Item& b) {
             if (a.value != b.value)
                 return a.value > b.value;

             // En cas d'égalité de valeur, on départage par index croissant

             return a.index < b.index;
         });

    double remaining = capacity;   // Capacité restante dans le sac

    // On parcourt les articles triés et on les prend tant qu'il reste de la place
    for (const Item& item : items) {

        if (remaining <= 0)        // Si le sac est plein, on arrête
            break;

        // On prend soit tout l'article (1.0), soit la fraction qui rentre encore
        double fraction = min(1.0, remaining / item.weight);

        double weightTaken = fraction * item.weight;  // Poids réellement pris
        double valueTaken = fraction * item.value;    // Valeur réellement gagnée

        // On enregistre l'article choisi (avec sa fraction et sa valeur)
        result.selectedItems.push_back({
            item.index,
            fraction,
            valueTaken
        });

        result.totalWeight += weightTaken;  // On cumule le poids pris
        result.maxValue += valueTaken;      // On cumule la valeur gagnée

        remaining -= weightTaken;           // On réduit la capacité restante
    }

    result.status = "COMPLETED";
    // ⚠️ Cet algorithme (tri par valeur) ne garantit PAS l'optimum
    result.optimality = "NOT VERIFIED";

    return result;
}


// Reference optimum for Fractional Knapsack.
// Sort by descending value/weight ratio.

double fractionalOptimalValue(vector<Item> items, double capacity) {

    // On supprime aussi les articles invalides (poids <= 0)
    items.erase(
        remove_if(items.begin(), items.end(),
                  [](const Item& item) {
                      return item.weight <= 0;
                  }),
        items.end()
    );

    // Tri par ratio valeur/poids décroissant → c'est CE tri qui donne l'optimum
    sort(items.begin(), items.end(),
         [](const Item& a, const Item& b) {

             double ratioA = static_cast<double>(a.value) / a.weight;
             double ratioB = static_cast<double>(b.value) / b.weight;

             if (ratioA != ratioB)
                 return ratioA > ratioB;   // Meilleur ratio en premier

             // En cas d'égalité de ratio, on départage par index
             return a.index < b.index;
         });

    double totalValue = 0.0;   // Valeur totale accumulée

    // On parcourt les articles dans l'ordre optimal et on remplit le sac
    for (const Item& item : items) {

        if (capacity <= 0)     // Sac plein → on arrête
            break;

        // Fraction à prendre : tout (1.0) ou ce qui reste de capacité
        double fraction = min(1.0, capacity / item.weight);

        totalValue += fraction * item.value;         // On ajoute la valeur prise
        capacity -= fraction * item.weight;          // On réduit la capacité restante
    }

    return totalValue;   // On renvoie la valeur optimale de référence
}