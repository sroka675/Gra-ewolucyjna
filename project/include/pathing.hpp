#ifndef INCLUDE_PATHING_HPP_
#define INCLUDE_PATHING_HPP_

#include "assureconditions.hpp"
#include "definitions.hpp"
#include "movementcosts.hpp"

#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <cmath>
#include <tuple>

//LLM: Poniższa funkcja została wygenerowana za pomocą ChatGPT. I znacznie zedytowana ręcznie

//do zrobienia: edycja algorytmu by działał na klasach
inline std::vector<int> shortestPath(
    const Plansza& plansza,
    const Organizm& organizm,
    int radius)
{
    const auto& board = plansza.getPlansza();

    const int N = static_cast<int>(board.size());
    const int M = static_cast<int>(board[0].size());
    const auto& pozycja = organizm.getPozycja();
    const int position_x = pozycja.first;
    const int position_y = pozycja.second;
    const auto cel = plansza.findCel();
    const int goal_x = cel.first;
    const int goal_y = cel.second;

    // Bounding box around starting position.
    const int min_x = std::max(0, position_x - radius);
    const int max_x = std::min(N - 1, position_x + radius);

    const int min_y = std::max(0, position_y - radius);
    const int max_y = std::min(M - 1, position_y + radius);

    // The local search matrix only contains the bounded region.
    if (!assureconditions::assurePathingCelWZasiegu(goal_x, goal_y, min_x, max_x, min_y, max_y))
        return {};

    const int width = max_x - min_x + 1;
    const int height = max_y - min_y + 1;

    // Generate costs only for the radius-bounded search area.
    std::vector<std::vector<float>> local_cost(
        width, std::vector<float>(height, 0.0f));

    static const MovementCosts movement_costs;
    for (int x = min_x; x <= max_x; ++x) {
        for (int y = min_y; y <= max_y; ++y) {
            local_cost[x - min_x][y - min_y] =
                movement_costs.calculateCost(
                    organizm.getCechy(),
                    board[static_cast<std::size_t>(x)]
                         [static_cast<std::size_t>(y)]);
        }
    }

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

            const float moveCost =
                local_cost[ix][iy] +
                local_cost[nix][niy];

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
    if (!assureconditions::assurePathingKosztDojscia(dist[goal_x - min_x][goal_y - min_y]))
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

    // Reverse the sequence of coordinate pairs without swapping x and y.
    for (std::size_t left = 0, right = path_xy.size() - 2U;
         left < right;
         left += 2U, right -= 2U) {
        std::swap(path_xy[left], path_xy[right]);
        std::swap(path_xy[left + 1U], path_xy[right + 1U]);
    }

    return path_xy;
}

#endif /* INCLUDE_PATHING_HPP_ */