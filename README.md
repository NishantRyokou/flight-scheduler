# Flight Scheduling using Dijkstra's Algorithm

## Overview
This program implements Dijkstra's algorithm to find the shortest travel time from a source airport to all other airports, considering:
- Multiple flights between the same airports
- 40-minute stopover time at intermediate airports
- Day wraparound for flights (e.g., 23:45 to 00:35 next day)

## Problem Statement
Given a database of flights with departure and arrival times, find the minimum travel time from a source airport to destination airports. The solution must account for:
1. Multiple flight options between airports
2. Mandatory 40-minute stopover at intermediate airports
3. Selecting the best available flight after accounting for stopover time

## Algorithm
The modified Dijkstra's algorithm works as follows:

1. **Initialization**: Set source airport distance to 0, all others to infinity
2. **Selection**: Pick unvisited airport with minimum total travel time
3. **Relaxation**: For each flight from current airport:
   - Calculate departure time (arrival time + 40 min stopover, except for source)
   - Find the best available flight after this departure time
   - Update destination if a shorter path is found
4. **Repeat** until all airports are visited

## Input Format
The input file contains flight information with tab-separated fields:
```
origin_airport departure_time destination_airport arrival_time
```

Example:
```
TEZ 0600 GAU 0645
TEZ 0705 GAU 0755
GAU 0730 KOL 0915
```

Time format: 24-hour (HHMM)

## Compilation
```bash
gcc -Wall -Wextra -std=c99 -o flight_scheduler flight_scheduler.c
```

Or using Makefile:
```bash
make
```

## Usage
```bash
./flight_scheduler
```

The program will prompt for:
1. Input file name (e.g., `flights.txt`)
2. Source airport code (e.g., `TEZ`)
3. Start time in HHMM format (e.g., `0600`)

## Output
The program displays:
- Total travel time from source to each destination
- Journey details including:
  - All intermediate airports
  - Arrival and departure times at each airport
  - Layover duration at intermediate airports

## Example Output
```
========== SHORTEST PATHS FROM TEZ ==========

=== Journey from TEZ to GAU ===
Total Travel Time: 45 minutes

Journey Details:
Airport    Arrival      Departure    Layover
-------    -------      ---------    -------
TEZ        -            0600         -
GAU        0645         -            -

=== Journey from TEZ to KOL ===
Total Travel Time: 435 minutes

Journey Details:
Airport    Arrival      Departure    Layover
-------    -------      ---------    -------
TEZ        -            0600         -
GAU        0645         0725         40
KOL        0915         -            -
```

## Data Structures

### Flight
```c
typedef struct {
    char origin[4];
    int departure;
    char destination[4];
    int arrival;
} Flight;
```

### Airport
```c
typedef struct {
    char code[4];
    int total_time;
    int arrival_time;
    int departure_time;
    char previous[4];
    int visited;
} Airport;
```

## Key Functions

- `timeToMinutes()`: Converts HHMM format to minutes
- `minutesToTime()`: Converts minutes back to HHMM format
- `findBestFlight()`: Finds the best available flight after a given time
- `dijkstra()`: Main algorithm implementation
- `printJourney()`: Displays the complete journey details

## Time Complexity
- O((V + E) log V) where V is number of airports and E is number of flights
- With the flight selection optimization, practical complexity is better

## Space Complexity
- O(V + E) for storing airports and flights

## Notes
- The program handles day wraparound automatically (e.g., 23:45 to 00:35)
- Stopover time is only applied at intermediate airports, not at source
- The algorithm finds the globally optimal path considering all constraints
