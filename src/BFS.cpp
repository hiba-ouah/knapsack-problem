
#include "knapsack.h"
#include <queue>
#include <vector>
#include <chrono>
#include <memory>

using namespace std;
using namespace std::chrono;

// Original BFS (kept unchanged)
struct Node {
    int level;
    int weight;
    int value;
    vector<int> selectedIndices;
};

Result knapsackBFS(const vector<Item>& items, int capacity) {

    Result result;
    result.numberOfItems = static_cast<int>(items.size());
    result.capacity = capacity;

    int n = static_cast<int>(items.size());

    if (capacity <= 0) {
        result.status = "COMPLETED";
        result.optimality = "YES";
        return result;
    }

    if (n > 20) {
        result.status = "SKIPPED (too many items for BFS)";
        return result;
    }

    queue<Node> q;
    q.push({0, 0, 0, {}});

    int bestValue = 0;
    int bestWeight = 0;
    vector<int> bestIndices;

    while (!q.empty()) {
        Node current = q.front();
        q.pop();

        if (current.level == n) {
            if (current.value > bestValue) {
                bestValue = current.value;
                bestWeight = current.weight;
                bestIndices = current.selectedIndices;
            }
            continue;
        }

        int i = current.level;

        if (current.weight + items[i].weight <= capacity) {
            Node withItem = current;
            withItem.level = i + 1;
            withItem.weight += items[i].weight;
            withItem.value += items[i].value;
            withItem.selectedIndices.push_back(i);
            q.push(withItem);
        }

        Node withoutItem = current;
        withoutItem.level = i + 1;
        q.push(withoutItem);
    }

    result.maxValue = bestValue;
    result.totalWeight = bestWeight;

    for (int i : bestIndices) {
        result.selectedItems.push_back({
            items[i].index,
            1.0,
            static_cast<double>(items[i].value)
        });
    }

    result.status = "COMPLETED";
    result.optimality = "YES (exhaustive search)";

    return result;
}

// New BFS with timeout and memory safeguards
Result knapsackBFSWithTimeout(
    const vector<Item>& items,
    int capacity,
    int timeLimitSeconds
) {
    struct PathNode {
        int itemPosition;
        shared_ptr<PathNode> previous;
    };

    struct BFSNode {
        int level;
        long long weight;
        long long value;
        shared_ptr<PathNode> path;
    };

    const size_t MAX_QUEUE_SIZE = 10000;
    const size_t MAX_EXPANDED_NODES = 100000;

    Result result;
    result.numberOfItems = static_cast<int>(items.size());
    result.capacity = capacity;

    auto start = steady_clock::now();
    auto deadline = start + seconds(timeLimitSeconds);

    if (capacity <= 0) {
        result.status = "COMPLETED";
        result.optimality = "YES";
        result.executionTimeMs = 0;
        return result;
    }

    queue<BFSNode> q;
    q.push({0, 0, 0, nullptr});

    long long bestValue = 0;
    long long bestWeight = 0;
    shared_ptr<PathNode> bestPath;

    size_t expandedNodes = 0;
    bool timedOut = false;
    bool resourceLimited = false;

    while (!q.empty()) {

        if (steady_clock::now() >= deadline) {
            timedOut = true;
            break;
        }

        if (expandedNodes >= MAX_EXPANDED_NODES) {
            resourceLimited = true;
            break;
        }

        BFSNode current = q.front();
        q.pop();

        expandedNodes++;

        if (current.value > bestValue) {
            bestValue = current.value;
            bestWeight = current.weight;
            bestPath = current.path;
        }

        if (current.level == static_cast<int>(items.size()))
            continue;

        int i = current.level;

        // Include current item if it fits
        if (current.weight + items[i].weight <= capacity) {

            if (q.size() >= MAX_QUEUE_SIZE) {
                resourceLimited = true;
                break;
            }

            auto newPath = make_shared<PathNode>(
                PathNode{i, current.path}
            );

            q.push({
                i + 1,
                current.weight + items[i].weight,
                current.value + items[i].value,
                newPath
            });
        }

        // Exclude current item
        if (q.size() >= MAX_QUEUE_SIZE) {
            resourceLimited = true;
            break;
        }

        q.push({
            i + 1,
            current.weight,
            current.value,
            current.path
        });
    }

    auto finish = steady_clock::now();

    result.executionTimeMs =
        duration<double, milli>(finish - start).count();

    result.maxValue = static_cast<double>(bestValue);
    result.totalWeight = static_cast<double>(bestWeight);

    // Reconstruct the best selection found
    while (bestPath) {
        int i = bestPath->itemPosition;

        result.selectedItems.push_back({
            items[i].index,
            1.0,
            static_cast<double>(items[i].value)
        });

        bestPath = bestPath->previous;
    }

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
        result.optimality = "YES (exhaustive search)";
    }

    return result;
}
