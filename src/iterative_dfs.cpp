#include "knapsack.h"
#include <stack>
#include <chrono>
#include <cstdint>
#include <memory>

using namespace std;
using namespace std::chrono;

// Original iterative DFS (kept unchanged)
Result iterativeDFS(const vector<Item>& items, int capacity) {

    Result result;
    result.numberOfItems = static_cast<int>(items.size());
    result.capacity = capacity;

    const int MAX_DFS_ITEMS = 20;   // Limite : au-delà de 20 articles, DFS explose (2^n)

    if (capacity <= 0) {
        result.status = "COMPLETED";
        result.optimality = "YES";
        return result;
    }

    // Protection 
     // SKIPPED : on ne lance pas l'algorithme car il serait trop lent.
    // Le DFS essaie 2^n combinaisons. Pour n > 20, ça dépasse 1 million → trop long.

    if (items.size() > MAX_DFS_ITEMS) {
        result.status = "SKIPPED (n > 20)";
        result.optimality = "NOT TESTED";
        return result;
    }

    // Structure d'un nœud de la pile DFS
    struct Node {
        int nextIndex;            // Prochain article à considérer
        long long currentWeight;  // Poids total actuel
        long long currentValue;   // Valeur totale actuelle
        uint64_t selectedMask;    // Masque binaire des articles choisis (bit i = article i pris)
    };

    auto start = high_resolution_clock::now();

    // Pile LIFO pour le parcours en profondeur (DFS)
    stack<Node> st;
    st.push({0, 0, 0, 0});   // Nœud racine : rien choisi

    long long bestValue = 0;
    long long bestWeight = 0;
    uint64_t bestMask = 0;

    while (!st.empty()) {
        Node current = st.top();   // On récupère le nœud au sommet
        st.pop();                  // On le retire de la pile

        // On met à jour la meilleure solution à chaque nœud visité
        if (current.currentValue > bestValue) {
            bestValue = current.currentValue;
            bestWeight = current.currentWeight;
            bestMask = current.selectedMask;
        }

        // Si on a traité tous les articles, pas d'enfants à générer
        if (current.nextIndex == static_cast<int>(items.size()))
            continue;

        int i = current.nextIndex;

        // Branche 1 : NE PAS prendre l'article i
        st.push({
            i + 1, current.currentWeight,
            current.currentValue, current.selectedMask
        });

        // Branche 2 : PRENDRE l'article i (si ça rentre dans le sac)
        if (current.currentWeight + items[i].weight <= capacity) {
            st.push({
                i + 1,
                current.currentWeight + items[i].weight,
                current.currentValue + items[i].value,
                // On met le bit i à 1 pour marquer l'article comme choisi
                current.selectedMask | (uint64_t(1) << i)
            });
        }
    }

    auto finish = high_resolution_clock::now();

    result.executionTimeMs =
        duration<double, milli>(finish - start).count();

    result.maxValue = static_cast<double>(bestValue);
    result.totalWeight = static_cast<double>(bestWeight);
    result.status = "COMPLETED";
    result.optimality = "YES (exhaustive search)";

    // Reconstruction : on lit le masque bit par bit pour retrouver les articles choisis
    for (int i = 0; i < static_cast<int>(items.size()); ++i) {
        if (bestMask & (uint64_t(1) << i)) {   // Si le bit i est à 1
            result.selectedItems.push_back({
                items[i].index, 1.0,
                static_cast<double>(items[i].value)
            });
        }
    }

    return result;
}

// New iterative DFS with timeout
Result iterativeDFSWithTimeout(
    const vector<Item>& items,
    int capacity,
    int timeLimitSeconds
) {
    // Structure de chemin (liste chaînée partagée) pour économiser la mémoire
    struct PathNode {
        int itemPosition;
        shared_ptr<PathNode> previous;
    };

    // Nœud de la pile DFS
    struct Node {
        int nextIndex;
        long long currentWeight;
        long long currentValue;
        shared_ptr<PathNode> path;   // Chemin des articles choisis
    };

    Result result;
    result.numberOfItems = static_cast<int>(items.size());
    result.capacity = capacity;

    auto start = steady_clock::now();
    auto deadline = start + seconds(timeLimitSeconds);

    stack<Node> st;
    st.push({0, 0, 0, nullptr});   // Nœud racine

    long long bestValue = 0;
    long long bestWeight = 0;
    shared_ptr<PathNode> bestPath;

    bool timedOut = false;

    while (!st.empty()) {

        // Vérification du temps limite à chaque itération
        if (steady_clock::now() >= deadline) {
            timedOut = true;
            break;
        }

        Node current = st.top();
        st.pop();

        // Mise à jour de la meilleure solution
        if (current.currentValue > bestValue) {
            bestValue = current.currentValue;
            bestWeight = current.currentWeight;
            bestPath = current.path;
        }

        if (current.nextIndex == static_cast<int>(items.size()))
            continue;

        int i = current.nextIndex;

        // Exclude current item : branche "ne pas prendre"
        st.push({
            i + 1,
            current.currentWeight,
            current.currentValue,
            current.path
        });

        // Include current item if it fits : branche "prendre"
        if (current.currentWeight + items[i].weight <= capacity) {

            // On crée un nouveau maillon de chemin (article i + ancien chemin)
            auto newPath = make_shared<PathNode>(
                PathNode{i, current.path}
            );

            st.push({
                i + 1,
                current.currentWeight + items[i].weight,
                current.currentValue + items[i].value,
                newPath
            });
        }
    }

    auto finish = steady_clock::now();

    result.executionTimeMs =
        duration<double, milli>(finish - start).count();

    result.maxValue = static_cast<double>(bestValue);
    result.totalWeight = static_cast<double>(bestWeight);

    // Reconstruction : on remonte la liste chaînée du meilleur chemin
    while (bestPath) {
        int i = bestPath->itemPosition;

        result.selectedItems.push_back({
            items[i].index,
            1.0,
            static_cast<double>(items[i].value)
        });

        bestPath = bestPath->previous;   // On remonte au maillon précédent
    }

    // Détermination du statut final selon ce qui s'est passé
    if (timedOut) {
        result.status = "TIMEOUT";
        result.optimality = "NOT VERIFIED";
    } else {
        result.status = "COMPLETED";
        result.optimality = "YES (exhaustive search)";
    }

    return result;
}