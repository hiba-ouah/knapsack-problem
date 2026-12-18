#include "knapsack.h"
#include <algorithm>

using namespace std;

Result highestRatioGreedy(vector<Item> items, double capacity) {

    Result result;
    result.numberOfItems = static_cast<int>(items.size());
    result.capacity = capacity;

    // Remove items with invalid weights
    items.erase(
        remove_if(items.begin(), items.end(),
                  [](const Item& item) {
                      return item.weight <= 0;
                  }),
        items.end()
    );

    // Sort by descending value/weight ratio

    // On trie les articles par ratio valeur/poids décroissant (meilleur ratio en premier)
    
    sort(items.begin(), items.end(),
         [](const Item& a, const Item& b) {

             double ratioA = static_cast<double>(a.value) / a.weight;
             double ratioB = static_cast<double>(b.value) / b.weight;

             // En cas d'égalité de ratio, on départage par index croissant
             if (ratioA == ratioB)
                 return a.index < b.index;

             return ratioA > ratioB;
         });

    double remainingCapacity = capacity;

    // Select items until the capacity is full
    for (const Item& item : items) {

        if (remainingCapacity <= 0)
            break;

        // On prend soit tout l'article (1.0), soit la fraction qui rentre encore
        double fraction = min(1.0, remainingCapacity / item.weight);

        double weightTaken = fraction * item.weight;
        double valueTaken = fraction * item.value;

        result.selectedItems.push_back({
            item.index,
            fraction,
            valueTaken
        });

        result.totalWeight += weightTaken;
        result.maxValue += valueTaken;

        remainingCapacity -= weightTaken;
    }

    result.status = "COMPLETED";
    result.optimality = "YES (fractional knapsack)";

    return result;
}