# Spatial Rider Matcher

Data Structures semester project (Fall 2024), rebuilt and documented for this portfolio.

The program matches delivery orders with nearby free riders. Riders are stored in a quadtree over a 1000 x 1000 city map, and a priority queue keeps the nearest 5 riders inside a radius of 90. A small geohash function is also included for zone codes. The GUI window shows the city map, rider points, the order radius, matched riders, and inputs for rider count, order position, radius, and nearest-rider count.

## Run

Open `index.html` in a browser for the map interface. Clicking the map sets the order location.

For the C++ benchmark:

```bash
g++ -std=c++17 -O2 -o rider_matcher main.cpp
./rider_matcher
```

## Output

```text
Spatial Delivery Rider & Geofence Matcher
Sample geohash for order at (250, 750): f00000

Correctness test: PASS
Edge-case test: PASS

Benchmark: nearest 5 free riders within radius 90
Riders	Brute ms	Brute QPS	Quadtree ms	Quadtree QPS
100	0.09		2140640		0.15		1329027
10000	5.28		37879		2.83		70725
100000	50.87		3931		22.62		8843
```

The quadtree is slower for only 100 riders because of tree overhead, but it pulls ahead at 10,000 and 100,000 riders.
