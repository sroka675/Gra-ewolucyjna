#ifndef INCLUDE_DEFINITIONS_HPP_
#define INCLUDE_DEFINITIONS_HPP_


#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <cmath>
#include <tuple>

//LLM: Poniższa funkcja została wygenerowana za pomocą ChatGPT. 
/*
Prompt:
===================================================================================
having:
std::vector<std::vector<float>> G being an N by M array and a graph where the cost of moving between 2 tiles [i][j], [k][l] is only possible if theyre adjacent (all 8) defined as G[i][j]+G[k][l];
and
int position_x < n
int position_y < m
and
int radius
and
int goal_x < n
int goal_y < m

implement a shortest path algorithm that returns the path_xy std::vector<int> of steps(0,0 at beginning, then x coordinate then y coordinate, then next step) (or an empty vector if not found) from position to goal (goal has to be in radius)
==========================================================================
z drobnymi edycjami
*/

//do zrobienia: edycja algorytmu by działał na klasach
std::vector<int> shortestPath(
    const std::vector<std::vector<float>>& G,
    int position_x,
    int position_y,
    int radius,
    int goal_x,
    int goal_y)
{
    const int N = static_cast<int>(G.size());
    if (N == 0 || radius < 0) return {};

    const int M = static_cast<int>(G[0].size());
    if (M == 0) return {};

    // Validate coordinates.
    if (position_x < 0 || position_x >= N ||
        position_y < 0 || position_y >= M ||
        goal_x < 0 || goal_x >= N ||
        goal_y < 0 || goal_y >= M)
        return {};

    // Validate grid dimensions.
    for (const auto& row : G)
        if (static_cast<int>(row.size()) != M)
            return {};

    // Bounding box around starting position.
    const int min_x = std::max(0, position_x - radius);
    const int max_x = std::min(N - 1, position_x + radius);

    const int min_y = std::max(0, position_y - radius);
    const int max_y = std::min(M - 1, position_y + radius);

    // Goal must be inside bounding box.
    if (goal_x < min_x || goal_x > max_x ||
        goal_y < min_y || goal_y > max_y)
        return {};

    const int width = max_x - min_x + 1;
    const int height = max_y - min_y + 1;

    const float INF = std::numeric_limits<float>::infinity();

    // Allocate only the local search area.
    std::vector<std::vector<float>> dist(
        width, std::vector<float>(height, INF));

    std::vector<std::vector<std::pair<int, int>>> parent(
        width,
        std::vector<std::pair<int, int>>(height, {-1, -1}));

    // Priority queue: cost, x, y.
    using Node = std::tuple<float, int, int>;

    std::priority_queue<
        Node,
        std::vector<Node>,
        std::greater<Node>
    > pq;

    dist[position_x - min_x][position_y - min_y] = 0.0f;
    pq.push({0.0f, position_x, position_y});

    // All 8 directions.
    const int directions[8][2] = {
        {-1, -1}, {-1, 0}, {-1, 1},
        { 0, -1},          { 0, 1},
        { 1, -1}, { 1, 0}, { 1, 1}
    };

    while (!pq.empty())
    {
        auto [cost, x, y] = pq.top();
        pq.pop();

        const int ix = x - min_x;
        const int iy = y - min_y;

        // Skip outdated queue entries.
        if (cost > dist[ix][iy])
            continue;

        // Goal reached.
        if (x == goal_x && y == goal_y)
            break;

        for (const auto& dir : directions)
        {
            const int nx = x + dir[0];
            const int ny = y + dir[1];

            // Stay inside bounding box.
            if (nx < min_x || nx > max_x ||
                ny < min_y || ny > max_y)
                continue;

            const int nix = nx - min_x;
            const int niy = ny - min_y;

            const float moveCost = G[x][y] + G[nx][ny];

            // Dijkstra requires non-negative edge weights.
            if (!std::isfinite(moveCost) || moveCost < 0)
                continue;

            const float newCost = cost + moveCost;

            if (newCost < dist[nix][niy])
            {
                dist[nix][niy] = newCost;
                parent[nix][niy] = {x, y};

                pq.push({newCost, nx, ny});
            }
        }
    }

    // No path found.
    if (!std::isfinite(
        dist[goal_x - min_x][goal_y - min_y]))
        return {};

    // Reconstruct path.
    std::vector<int> path_xy;

    int x = goal_x;
    int y = goal_y;

    while (true)
    {
        path_xy.push_back(x);
        path_xy.push_back(y);

        if (x == position_x && y == position_y)
            break;

        auto [px, py] = parent[x - min_x][y - min_y];

        if (px == -1 || py == -1)
            return {};

        x = px;
        y = py;
    }

    // Reverse coordinate pairs.
    std::reverse(path_xy.begin(), path_xy.end());

    return path_xy;
}

#endif /* INCLUDE_DEFINITIONS_HPP_ */