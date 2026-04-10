#include <iostream>
#include <climits>
using namespace std;

#define N 4  // You can change number of cities

int final_path[N + 1];
bool visited[N];
int final_res = INT_MAX;

// Function to copy path
void copyToFinal(int curr_path[]) {
    for (int i = 0; i < N; i++)
        final_path[i] = curr_path[i];
}

// Function to find minimum edge cost
int firstMin(int adj[N][N], int i) {
    int min = INT_MAX;
    for (int k = 0; k < N; k++)
        if (adj[i][k] < min && i != k)
            min = adj[i][k];
    return min;
}

// Function to find second minimum edge cost
int secondMin(int adj[N][N], int i) {
    int first = INT_MAX, second = INT_MAX;
    for (int j = 0; j < N; j++) {
        if (i == j)
            continue;

        if (adj[i][j] <= first) {
            second = first;
            first = adj[i][j];
        }
        else if (adj[i][j] < second && adj[i][j] != first)
            second = adj[i][j];
    }
    return second;
}

// Branch and Bound function
void TSPRec(int adj[N][N], int curr_bound, int curr_weight,
            int level, int curr_path[]) {

    if (level == N) {
        if (curr_weight < final_res) {
            copyToFinal(curr_path);
            final_res = curr_weight;
        }
        return;
    }

    for (int i = 0; i < N; i++) {

        if (adj[curr_path[level - 1]][i] != 0 &&
            visited[i] == false) {

            int temp = curr_bound;
            curr_weight += adj[curr_path[level - 1]][i];

            if (level == 1)
                curr_bound -= ((firstMin(adj, curr_path[level - 1]) +
                                firstMin(adj, i)) / 2);
            else
                curr_bound -= ((secondMin(adj, curr_path[level - 1]) +
                                firstMin(adj, i)) / 2);

            if (curr_bound + curr_weight < final_res) {
                curr_path[level] = i;
                visited[i] = true;

                TSPRec(adj, curr_bound, curr_weight,
                       level + 1, curr_path);
            }

            curr_weight -= adj[curr_path[level - 1]][i];
            curr_bound = temp;

            for (int j = 0; j < N; j++)
                visited[j] = false;

            for (int j = 0; j < level; j++)
                visited[curr_path[j]] = true;
        }
    }
}

// Main function
void TSP(int adj[N][N]) {
    int curr_path[N + 1];
    int curr_bound = 0;

    for (int i = 0; i < N; i++)
        curr_bound += (firstMin(adj, i) + secondMin(adj, i));

    curr_bound = (curr_bound % 2) ? curr_bound / 2 + 1 : curr_bound / 2;

    for (int i = 0; i < N; i++)
        visited[i] = false;

    visited[0] = true;
    curr_path[0] = 0;

    TSPRec(adj, curr_bound, 0, 1, curr_path);

    cout << "Minimum cost: " << final_res << endl;
    cout << "Path: ";

    for (int i = 0; i < N; i++)
        cout << final_path[i] << " -> ";
}
 
// Driver code
int main() {

    int adj[N][N] = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };

    TSP(adj);

    return 0;
}
