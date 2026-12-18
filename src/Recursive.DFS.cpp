
#include "knapsack.h"
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Maximum safe recursion depth for the additional benchmark
const int MAX_RECURSION_DEPTH = 1000;

// Recursive DFS helper with timeout and recursion-depth protection
Result recursiveDFSHelper(
    const vector<Item>& items,
    int i,
    int capacity,
    steady_clock::time_point deadline,
    bool& timedOut,
    bool& resourceLimited
) {
    // Check time limit
    if (steady_clock::now() >= deadline) {
        timedOut = true;
        return {};
    }

    // Base cases
    if (i >= static_cast<int>(items.size()) || capacity <= 0) {
        return {};
    }

    // Protect against excessive recursion depth
    if (i >= MAX_RECURSION_DEPTH) {
        resourceLimited = true;
        return {};
    }

    if (timedOut || resourceLimited) {
        return {};
    }

    // Option 1: Exclude current item
    Result exclude = recursiveDFSHelper(
        items,
        i + 1,
        capacity,
        deadline,
        timedOut,
        resourceLimited
    );

    if (timedOut || resourceLimited) {
        return {};
    }

    // Option 2: Include current item
    Result include;

    if (items[i].weight <= capacity) {
        include = recursiveDFSHelper(
            items,
            i + 1,
            capacity - items[i].weight,
            deadline,
            timedOut,
            resourceLimited
        );

        if (timedOut || resourceLimited) {
            return {};
        }

        include.maxValue += items[i].value;
        include.totalWeight += items[i].weight;

        include.selectedItems.push_back({
            items[i].index,
            1.0,
            static_cast<double>(items[i].value)
        });
    }

    return (include.maxValue > exclude.maxValue)
           ? include : exclude;
}


// Original Recursive DFS (kept unchanged)
Result recursiveDFS(
    const vector<Item>& items,
    int i,
    int capacity
) {
    if (i >= static_cast<int>(items.size()) || capacity <= 0) {
        return {};
    }

    Result exclude = recursiveDFS(items, i + 1, capacity);

    Result include;

    if (items[i].weight <= capacity) {
        include = recursiveDFS(
            items,
            i + 1,
            capacity - items[i].weight
        );

        include.maxValue += items[i].value;
        include.totalWeight += items[i].weight;

        include.selectedItems.push_back({
            items[i].index,
            1.0,
            static_cast<double>(items[i].value)
        });
    }

    return (include.maxValue > exclude.maxValue)
           ? include : exclude;
}


// New Recursive DFS for the additional benchmark
Result recursiveDFSWithTimeout(
    const vector<Item>& items,
    int capacity,
    int timeLimitSeconds
) {
    auto start = steady_clock::now();
    auto deadline = start + seconds(timeLimitSeconds);

    bool timedOut = false;
    bool resourceLimited = false;

    Result result = recursiveDFSHelper(
        items,
        0,
        capacity,
        deadline,
        timedOut,
        resourceLimited
    );

    auto finish = steady_clock::now();

    result.numberOfItems = static_cast<int>(items.size());
    result.capacity = capacity;

    result.executionTimeMs =
        duration<double, milli>(finish - start).count();

    if (timedOut) {
        result.status = "TIMEOUT";
        result.optimality = "NOT VERIFIED";
    }
    else if (resourceLimited) {
        result.status = "RESOURCE_LIMIT";
        result.optimality = "NOT VERIFIED";
    }
    else {
        result.status = "COMPLETED";
        result.optimality = "YES (exact)";
    }

    return result;
}
