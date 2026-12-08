# Traffic-Aware Route Optimization

A C++ project for an Algorithms course that models a road network as a directed, weighted graph. It uses Dijkstra's algorithm with a min-priority queue to find routes based on distance, travel time, or cost.

## Features

- Find the shortest, fastest, and cheapest routes.
- Update traffic conditions and close or reopen roads.
- Display the network and each route's path, distance, time, and cost.
- Handle unreachable destinations and validate road inputs.

Intersections are numbered from `0` to `V - 1`. Roads are one-way; add a separate reverse edge for two-way travel. Closed roads are excluded from route searches.

## Route Weights

| Route type | Weight per road |
| --- | --- |
| Shortest | Distance in km |
| Fastest | `(distance / speedLimit) * trafficFactor * 60` minutes |
| Cheapest | `distance * 500 + tollCost` UZS |

Speed limits use km/h. The model assumes a fixed fuel cost of **500 UZS/km**. New roads have a traffic factor of `1.0`; a factor of `2.0` doubles travel time. Currently, `updateTraffic` accepts only factors greater than `1.0`.

## Build and Run

Requires a C++17-compatible compiler. From the project root:

```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o route_optimizer
./route_optimizer
```

## Demo

The program runs predefined scenarios in `src/main.cpp`, including heavy traffic, road closure and reopening, and an unreachable destination. The initial network produces:

| Objective | Path | Distance | Time | Cost |
| --- | --- | --- | --- | --- |
| Shortest | `0 → 1 → 4` | 6 km | 12 min | 9,000 UZS |
| Fastest | `0 → 2 → 4` | 10 km | 6 min | 7,000 UZS |
| Cheapest | `0 → 3 → 4` | 8 km | 12 min | 4,000 UZS |

To try another network, edit the road definitions and route queries in `main()`. Each query returns a `Route` containing the path and all three totals; `found` is `false` when no route exists.
