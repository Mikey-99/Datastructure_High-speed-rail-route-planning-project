#ifndef ROUTE_PLANNER_H
#define ROUTE_PLANNER_H

#include <algorithm>
#include <functional>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <unordered_map>
#include <vector>

struct Edge
{
    int from;
    int to;
    int distance;
    int line;
};

struct RouteResult
{
    bool found = false;
    long long weight = 0;
    int transfers = 0;
    std::vector<Edge> steps;
    std::vector<int> visits;
};

enum class RouteObjective { Distance, EstimatedTime };

namespace route_detail
{
constexpr int walkLine = 90;
constexpr int transferSeconds = 5 * 60;

inline long long travelSeconds(const Edge& edge)
{
    // Each distance unit is 100 m. Use 40 km/h by rail and 4.5 km/h on foot.
    return static_cast<long long>(edge.distance) * (edge.line == walkLine ? 80 : 9);
}

struct Leg
{
    int station = -1;
    int lastLine = 0;
    long long weight = 0;
    int transfers = 0;
    std::vector<Edge> steps;
};

inline Leg findNextStop(const std::vector<std::vector<Edge>>& graph,
    const std::unordered_map<int, int>& lineIndex, const std::vector<int>& targetOrder,
    int start, int lastLine, RouteObjective objective)
{
    using Cost = std::tuple<long long, int, int>;
    struct State
    {
        Cost cost{};
        int previous = -1;
        Edge step{};
    };

    const int lineCount = static_cast<int>(lineIndex.size());
    const int initial = start * lineCount + lastLine;
    std::vector<State> states(graph.size() * lineCount);
    std::vector<bool> reached(states.size(), false);
    using Entry = std::pair<Cost, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
    reached[initial] = true;
    pending.emplace(Cost{0, 0, 0}, initial);

    int bestState = -1;
    while (!pending.empty())
    {
        const auto [cost, state] = pending.top();
        pending.pop();
        if (cost != states[state].cost)
            continue;

        const int station = state / lineCount;
        const int previousLine = state % lineCount;
        const auto [score, transfers, hops] = cost;
        if (bestState != -1 && score > std::get<0>(states[bestState].cost))
            break;

        // Equal-weight destinations are chosen by input order, as in Planning().
        if (targetOrder[station] != -1 &&
            (bestState == -1 || targetOrder[station] < targetOrder[bestState / lineCount]))
        {
            bestState = state;
            if (targetOrder[station] == 0)
                break;
        }

        for (const Edge& edge : graph[station])
        {
            const int nextLine = edge.line == walkLine ? previousLine : lineIndex.at(edge.line);
            const int nextState = edge.to * lineCount + nextLine;
            const int change = previousLine != 0 && nextLine != previousLine ? 1 : 0;
            // Within a destination, prefer fewer transfers and then fewer edges.
            const long long stepScore = objective == RouteObjective::Distance ? edge.distance
                : travelSeconds(edge) + transferSeconds * change;
            const Cost nextCost{score + stepScore, transfers + change, hops + 1};
            if (!reached[nextState] || nextCost < states[nextState].cost)
            {
                states[nextState] = {nextCost, state, edge};
                reached[nextState] = true;
                pending.emplace(nextCost, nextState);
            }
        }
    }
    if (bestState == -1)
        return {};

    const auto& cost = states[bestState].cost;
    Leg leg{bestState / lineCount, bestState % lineCount, 0, std::get<1>(cost), {}};
    for (int cursor = bestState; cursor != initial; cursor = states[cursor].previous)
    {
        leg.steps.push_back(states[cursor].step);
        leg.weight += states[cursor].step.distance;
    }
    std::reverse(leg.steps.begin(), leg.steps.end());
    return leg;
}
}

inline RouteResult planRoute(int stationCount, const std::vector<Edge>& edges, int start,
    const std::vector<int>& targets, RouteObjective objective = RouteObjective::Distance)
{
    if (start < 0 || start >= stationCount || targets.empty())
        throw std::invalid_argument("A valid start station and at least one destination are required");

    std::vector<int> targetOrder(stationCount, -1);
    std::vector<int> orderedTargets;
    for (int i = 0; i < static_cast<int>(targets.size()); ++i)
    {
        const int target = targets[i];
        if (target < 0 || target >= stationCount)
            throw std::invalid_argument("Station ID is outside the network");
        if (target != start && targetOrder[target] == -1)
        {
            targetOrder[target] = i;
            orderedTargets.push_back(target);
        }
    }

    std::vector<std::vector<Edge>> graph(stationCount);
    std::unordered_map<int, int> lineIndex{{0, 0}};
    for (const Edge& edge : edges)
    {
        if (edge.from < 0 || edge.from >= stationCount || edge.to < 0 ||
            edge.to >= stationCount || edge.distance < 0 || edge.line <= 0)
            throw std::invalid_argument("Invalid edge in the network data");
        graph[edge.from].push_back(edge);
        graph[edge.to].push_back({edge.to, edge.from, edge.distance, edge.line});
        if (edge.line != route_detail::walkLine)
            lineIndex.emplace(edge.line, static_cast<int>(lineIndex.size()));
    }

    RouteResult result;
    result.found = true;
    int station = start;
    int lastLine = 0;
    std::vector<int> nextTarget(stationCount, -1);
    while (result.visits.size() < orderedTargets.size())
    {
        if (objective == RouteObjective::EstimatedTime)
            nextTarget[orderedTargets[result.visits.size()]] = 0;
        const auto& activeTargets = objective == RouteObjective::Distance ? targetOrder : nextTarget;
        const auto leg = route_detail::findNextStop(graph, lineIndex, activeTargets, station, lastLine, objective);
        if (leg.station == -1)
            return {};
        station = leg.station;
        lastLine = leg.lastLine;
        targetOrder[station] = -1;
        nextTarget[station] = -1;
        result.weight += leg.weight;
        result.transfers += leg.transfers;
        result.visits.push_back(station);
        result.steps.insert(result.steps.end(), leg.steps.begin(), leg.steps.end());
    }
    return result;
}

inline long long estimatedRouteSeconds(const RouteResult& route)
{
    long long seconds = static_cast<long long>(route_detail::transferSeconds) * route.transfers;
    for (const Edge& edge : route.steps)
        seconds += route_detail::travelSeconds(edge);
    return seconds;
}

#endif
