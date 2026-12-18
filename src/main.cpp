#include "knapsack.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// Dataset location
// Chemin vers le dossier contenant les datasets (instances + items)
const string DATASET_PATH =
    R"(C:\Users\ABL\OneDrive\Desktop\knapsack_dataset_students)";

const int REPETITIONS = 10;   // On répète chaque algorithme 10 fois pour calculer un temps moyen
const int DFS_LIMIT = 10;     // DFS/BFS testés uniquement sur les 10 premières instances (trop lents)

// Structure représentant une instance du problème
struct Instance {
    string id;              // Identifiant de l'instance
    string family;          // Famille (ex: knapsack_n0010)
    int n;                  
    int replicate;          // Numéro de répétition
    int capacity;           // Capacité du sac
    vector<Item> items;     // Liste des articles de cette instance
};

// Read one CSV line

// Découpe une ligne CSV en plusieurs champs séparés par des virgules

vector<string> splitCSV(const string& line) {
    vector<string> fields;
    string field;
    stringstream ss(line);

    while (getline(ss, field, ',')) {   // Lire jusqu'à la prochaine virgule
        fields.push_back(field);
    }

    return fields;
}

// Read instances and their corresponding items
// Charge les instances + leurs articles depuis les 2 fichiers CSV du dossier
bool loadDataset(
    const string& folder,
    vector<Instance>& instances
) {
    // Construction des chemins vers les 2 fichiers CSV
    string instanceFile =
        DATASET_PATH + "\\" + folder + "\\instances_" +
        folder.substr(9) + ".csv";

    string itemFile =
        DATASET_PATH + "\\" + folder + "\\items_" +
        folder.substr(9) + ".csv";

    ifstream inInstances(instanceFile);
    ifstream inItems(itemFile);

    if (!inInstances || !inItems) {
        cout << "Cannot open dataset: " << folder << endl;
        return false;   // Échec d'ouverture
    }

    // Map : id d'instance → liste de ses articles
    unordered_map<string, vector<Item>> itemsByInstance;

    string line;
    getline(inInstances, line); // Skip header  → ignore la ligne d'en-tête

    // Lecture des instances
    while (getline(inInstances, line)) {
        vector<string> fields = splitCSV(line);

        if (fields.size() < 5) continue;   // Ligne incomplète → on ignore

        Instance instance;
        instance.id = fields[0];
        instance.family = fields[1];
        instance.n = stoi(fields[2]);          // stoi = string → int
        instance.replicate = stoi(fields[3]);
        instance.capacity = stoi(fields[4]);

        instances.push_back(instance);
    }

    getline(inItems, line); // Skip header  → ignore la ligne d'en-tête

    // Lecture des articles (regroupés par instance)
    while (getline(inItems, line)) {
        vector<string> fields = splitCSV(line);

        if (fields.size() < 4) continue;

        Item item;
        item.index = stoi(fields[1]);
        item.weight = stoi(fields[2]);
        item.value = stoi(fields[3]);

        // On ajoute l'article à l'instance correspondante (fields[0] = id instance)
        itemsByInstance[fields[0]].push_back(item);
    }

    // Association des articles à chaque instance
    for (Instance& instance : instances) {
        instance.items = itemsByInstance[instance.id];
    }

    return true;
}

// Write one benchmark result
// Écrit une ligne de résultat dans le fichier CSV de sortie
void writeResult(
    ofstream& output,
    const string& algorithm,
    const Instance& instance,
    const Result& result,
    double averageTime,
    double fractionalReference
) {
    output << algorithm << ","
           << instance.n << ","
           << instance.id << ","
           << instance.capacity << ","
           << REPETITIONS << ","
           << fixed << setprecision(6) << averageTime << ","  // 6 décimales
           << result.maxValue << ","
           << result.totalWeight << ","
           << result.status << ","
           << result.optimality << ","
           << fractionalReference << "\n";
}

// Run an algorithm 10 times and calculate its average time
// Lance une fonction (algorithme) REPETITIONS fois et calcule son temps moyen
template <typename Function>
void benchmark(
    ofstream& output,
    const string& algorithm,
    const Instance& instance,
    Function function,
    double fractionalReference
) {
    Result result;
    double totalTime = 0.0;

    for (int repetition = 0; repetition < REPETITIONS; repetition++) {

        auto start = high_resolution_clock::now();   // Début du chrono

        result = function();                          // Exécution de l'algorithme

        auto finish = high_resolution_clock::now();  // Fin du chrono

        double elapsed =
            duration<double, milli>(finish - start).count();

        totalTime += elapsed;
    }

    double averageTime = totalTime / REPETITIONS;   // Temps moyen

    result.executionTimeMs = averageTime;
    result.numberOfItems = instance.n;
    result.capacity = instance.capacity;

    writeResult(
        output, algorithm, instance,
        result, averageTime, fractionalReference
    );
}

// Record an algorithm that was skipped
// Écrit une ligne "SKIPPED" quand un algorithme n'est pas exécuté (ex: n > 20)
void writeSkipped(
    ofstream& output,
    const string& algorithm,
    const Instance& instance
) {
    Result result;
    result.status = "SKIPPED (item limit)";
    result.optimality = "NOT VERIFIED";

    writeResult(
        output, algorithm, instance,
        result, 0.0, 0.0
    );
}

int main() {

    // Liste des dossiers de datasets à traiter (du plus petit au plus grand)
    vector<string> folders = {
        "knapsack_n0010",
        "knapsack_n0020",
        "knapsack_n0030",
        "knapsack_n0050",
        "knapsack_n0075",
        "knapsack_n0100",
        "knapsack_n0150",
        "knapsack_n0250",
        "knapsack_n0400",
        "knapsack_n0650",
        "knapsack_n1000",
        "knapsack_n1600",
        "knapsack_n2500",
        "knapsack_n4000",
        "knapsack_n10000"
    };

    // Ouverture du fichier CSV de sortie
    ofstream output(
        R"(C:\Users\ABL\OneDrive\Desktop\benchmark_results.csv)"
    );

    if (!output) {
        cout << "Cannot create output CSV file!" << endl;
        return 1;
    }

    // En-tête du fichier CSV
    output
        << "Algorithm,n,Instance_ID,Capacity,Repetitions,"
        << "Average_Time_ms,Value,Weight,Status,Optimality,"
        << "Fractional_Reference\n";

    // Boucle principale : pour chaque dossier de dataset
    for (const string& folder : folders) {

        cout << "\nLoading " << folder << "..." << endl;

        vector<Instance> instances;

        if (!loadDataset(folder, instances)) {
            continue;   // Si échec, on passe au dossier suivant
        }

        cout << instances.size() << " instances loaded." << endl;

        // Boucle sur toutes les instances du dataset
        for (size_t i = 0; i < instances.size(); i++) {

            Instance& instance = instances[i];

            cout << "\rTesting " << instance.id
                 << " (" << i + 1 << "/" << instances.size()
                 << ")" << flush;

            // DFS et BFS : testés uniquement sur les 10 premières instances
            // (car ils sont très lents sur les grandes instances)
            if (i < DFS_LIMIT) {

                if (instance.items.size() <= 20) {

                    // DFS récursif : on force le status/optimality
                    benchmark(output, "Recursive DFS", instance,
                        [&]() {
                            Result r = recursiveDFS(
                                instance.items, 0, instance.capacity
                            );
                            r.status = "COMPLETED";
                            r.optimality = "YES (exact)";
                            return r;
                        }, 0.0);

                    // DFS itératif
                    benchmark(output, "Iterative DFS", instance,
                        [&]() {
                            return iterativeDFS(
                                instance.items, instance.capacity
                            );
                        }, 0.0);

                    // BFS
                    benchmark(output, "BFS", instance,
                        [&]() {
                            return knapsackBFS(
                                instance.items, instance.capacity
                            );
                        }, 0.0);

                } else {
                    // Trop d'articles → on note "SKIPPED" pour ces 3 algos
                    writeSkipped(output, "Recursive DFS", instance);
                    writeSkipped(output, "Iterative DFS", instance);
                    writeSkipped(output, "BFS", instance);
                }
            }

            // Dynamic Programming — Top-Down (récursif + mémoïsation)
            benchmark(output, "Top-Down DP", instance,
                [&]() {
                    return solveTopDown(
                        instance.items, instance.capacity
                    );
                }, 0.0);

            // Dynamic Programming — Bottom-Up (table remplie itérativement)
            benchmark(output, "Bottom-Up DP", instance,
                [&]() {
                    vector<vector<int>> dp;
                    return knapsackBottomUp(
                        instance.items, instance.capacity, dp
                    );
                }, 0.0);

            // Fractional reference for greedy comparisons
            // Valeur optimale du knapsack fractionnaire (référence pour comparer les gloutons)
            double fractionalReference =
                fractionalOptimalValue(
                    instance.items, instance.capacity
                );

            // Three Greedy algorithms
            // Glouton 1 : tri par valeur décroissante
            benchmark(output, "Highest Value Greedy", instance,
                [&]() {
                    return highestValueGreedy(
                        instance.items, instance.capacity
                    );
                }, fractionalReference);

            // Glouton 2 : tri par poids croissant
            benchmark(output, "Lowest Weight Greedy", instance,
                [&]() {
                    return lowestWeightGreedy(
                        instance.items, instance.capacity
                    );
                }, fractionalReference);

            // Glouton 3 : tri par ratio valeur/poids décroissant (le meilleur)
            benchmark(output, "Highest Ratio Greedy", instance,
                [&]() {
                    return highestRatioGreedy(
                        instance.items, instance.capacity
                    );
                }, fractionalReference);
        }

        cout << "\nFinished " << folder << endl;
        output.flush();   // Force l'écriture dans le fichier
    }

    output.close();   // Fermeture du fichier de résultats

    cout << "\n\nAll tests finished!" << endl;
    cout << "Results saved to Desktop: benchmark_results.csv" << endl;

    return 0;
}