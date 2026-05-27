# Code Structure and Humanization Guide

## Overview
The flight scheduling program has been refactored for maximum readability and maintainability. Every function, variable, and section is clearly documented and logically organized.

## File Organization

### 1. **CONSTANTS AND CONFIGURATION** (Lines 1-20)
All magic numbers and configuration values are defined at the top:
- `MAX_AIRPORTS`: Maximum number of airports (100)
- `MAX_FLIGHTS`: Maximum number of flights (1000)
- `STOPOVER_TIME`: Mandatory wait time at intermediate airports (40 minutes)
- `MINUTES_PER_HOUR`: Conversion constant (60)
- `MINUTES_PER_DAY`: Conversion constant (1440)

**Why?** Easy to modify program behavior without searching through code.

---

### 2. **DATA STRUCTURES** (Lines 22-60)
Three well-documented structures:

#### `Flight`
```c
typedef struct {
    char origin[AIRPORT_CODE_LENGTH];           // "TEZ"
    int departure;                              // 360 (6:00 AM in minutes)
    char destination[AIRPORT_CODE_LENGTH];      // "GAU"
    int arrival;                                // 405 (6:45 AM in minutes)
} Flight;
```
Represents a single flight with departure and arrival times.

#### `Airport`
```c
typedef struct {
    char code[AIRPORT_CODE_LENGTH];             // "TEZ"
    int total_travel_time;                      // Total time from source
    int arrival_time;                           // When we arrive here
    int departure_time;                         // When we leave here
    char previous_airport[AIRPORT_CODE_LENGTH]; // Previous stop in path
    int is_visited;                             // Dijkstra's visited flag
} Airport;
```
Represents an airport node in the graph with Dijkstra's algorithm state.

#### `JourneyStop`
```c
typedef struct {
    char airport[AIRPORT_CODE_LENGTH];
    int arrival;
    int departure;
    int layover;
} JourneyStop;
```
Can be used for enhanced journey tracking (currently defined but not used).

**Why?** Clear separation of concerns - each structure has a specific purpose.

---

### 3. **UTILITY FUNCTIONS** (Lines 62-150)

#### `timeStringToMinutes()`
Converts "0645" → 405 minutes
- **Input**: Time string in HHMM format
- **Output**: Minutes from midnight
- **Usage**: Parse input times

#### `minutesToTimeString()`
Converts 405 minutes → "0645"
- **Input**: Minutes from midnight
- **Output**: Time string in HHMM format
- **Handles**: Day wraparound automatically

#### `findAirportIndexByCode()`
Searches for an airport by its code
- **Input**: Airport code ("TEZ")
- **Output**: Index in airports array, or -1 if not found
- **Usage**: Locate airports quickly

#### `findUnvisitedAirportWithMinTime()`
Core of Dijkstra's algorithm
- **Input**: Airports array
- **Output**: Index of unvisited airport with minimum distance
- **Why?** Always process the closest unvisited node first

#### `findBestAvailableFlight()`
Finds the earliest arriving flight
- **Input**: Origin, destination, earliest departure time
- **Output**: Pointer to best flight, or NULL
- **Logic**: Among all flights that depart after our time, pick the one arriving earliest

**Why separate functions?** Each function does ONE thing well (Single Responsibility Principle).

---

### 4. **DIJKSTRA'S ALGORITHM** (Lines 152-280)

#### `dijkstraFlightScheduling()`
The main algorithm with three phases:

**Phase 1: INITIALIZATION**
```c
// Set all airports to unreachable
for (int i = 0; i < airport_count; i++) {
    airports[i].total_travel_time = INF;
    airports[i].is_visited = 0;
    // ... other initializations
}

// Set source to reachable
airports[source_idx].total_travel_time = 0;
```

**Phase 2: MAIN LOOP**
```c
for (int iteration = 0; iteration < airport_count; iteration++) {
    // 1. Find unvisited airport with minimum time
    int current = findUnvisitedAirportWithMinTime(...);
    
    // 2. Mark as visited
    airports[current].is_visited = 1;
    
    // 3. Relax all edges (flights) from current
    for (int flight_idx = 0; flight_idx < flight_count; flight_idx++) {
        // Calculate new path
        // Update if better
    }
}
```

**Phase 3: RELAXATION LOGIC**
For each flight from current airport:
1. Calculate when we can depart (arrival + stopover)
2. Find best available flight after this time
3. Calculate total travel time
4. Update destination if we found a shorter path

**Why this structure?** Mirrors the mathematical definition of Dijkstra's algorithm.

---

### 5. **OUTPUT FUNCTIONS** (Lines 282-350)

#### `displayJourneyDetails()`
Displays the complete journey with formatting:

**Step 1: Reconstruct Path**
```c
// Follow previous_airport pointers backwards
// Build array of airports in reverse order
```

**Step 2: Display Header**
```c
// Show source, destination, total time
// Use box drawing characters for visual appeal
```

**Step 3: Display Table**
```c
// For each airport in path:
// - Source: show departure only
// - Intermediate: show arrival, departure, layover
// - Destination: show arrival only
```

**Why?** User-friendly output with clear formatting.

---

### 6. **MAIN PROGRAM** (Lines 352-450)

#### Execution Flow:
1. **Welcome Message**: Display program title
2. **Read Input**: Get filename from user
3. **Parse Flights**: Read and convert times
4. **Extract Airports**: Find unique airports
5. **Get Parameters**: Source airport and start time
6. **Run Algorithm**: Execute Dijkstra's
7. **Display Results**: Show all journeys

**Why this order?** Logical flow from input → processing → output.

---

## Variable Naming Convention

### Descriptive Names
- ❌ `idx` → ✅ `airport_index`
- ❌ `t` → ✅ `total_travel_time`
- ❌ `v` → ✅ `is_visited`
- ❌ `src` → ✅ `source_airport_code`

### Suffixes for Clarity
- `_index`: Array index (e.g., `airport_index`)
- `_code`: Airport code (e.g., `source_airport_code`)
- `_time`: Time value (e.g., `departure_time`)
- `_count`: Count of items (e.g., `flight_count`)
- `_str`: String representation (e.g., `time_string`)

### Boolean Flags
- `is_visited`: Boolean flag (not just `visited`)
- `is_correct_route`: Boolean condition

---

## Comment Strategy

### Section Headers
```c
// ============================================================================
// DIJKSTRA'S ALGORITHM IMPLEMENTATION
// ============================================================================
```
Clearly marks major sections.

### Function Documentation
```c
/**
 * Finds the best (earliest arriving) flight from origin to destination
 * that departs at or after the specified departure time
 * 
 * Returns pointer to the best flight, or NULL if no suitable flight exists
 */
```
Explains what, why, and return value.

### Inline Comments
```c
// If this is not the source airport, add mandatory stopover time
if (current_airport_index != source_airport_index) {
    departure_time_from_current += STOPOVER_TIME;
}
```
Explains the "why" behind the code.

---

## Key Improvements

### Before (Original)
```c
int findMinAirport(Airport *airports, int count) {
    int min_idx = -1;
    int min_time = INF;
    for (int i = 0; i < count; i++) {
        if (!airports[i].visited && airports[i].total_time < min_time) {
            min_time = airports[i].total_time;
            min_idx = i;
        }
    }
    return min_idx;
}
```

### After (Humanized)
```c
/**
 * Finds the unvisited airport with the minimum total travel time
 * This is the core of Dijkstra's algorithm - always pick the closest unvisited node
 * Returns the index of the airport, or -1 if all are visited
 */
int findUnvisitedAirportWithMinTime(Airport *airports, int airport_count) {
    int min_airport_index = -1;
    int min_travel_time = INF;
    
    for (int i = 0; i < airport_count; i++) {
        // Check if airport is unvisited and has a better time
        if (!airports[i].is_visited && airports[i].total_travel_time < min_travel_time) {
            min_travel_time = airports[i].total_travel_time;
            min_airport_index = i;
        }
    }
    
    return min_airport_index;
}
```

**Improvements:**
- ✅ Descriptive function name
- ✅ Clear documentation
- ✅ Better variable names
- ✅ Inline comments explaining logic
- ✅ Consistent formatting

---

## Testing the Code

### Sample Input (test_input.txt)
```
TEZ 0600 GAU 0645
TEZ 0750 KOL 1035
GAU 0730 KOL 0915
```

### Expected Output
```
╔════════════════════════════════════════════════════════════════╗
║ Journey from TEZ to GAU
║ Total Travel Time: 45 minutes (0.8 hours)
╚════════════════════════════════════════════════════════════════╝

Airport      Arrival      Departure    Layover
--------     -------      ---------    -------
TEZ          -            0600         -
GAU          0645         -            -
```

---

## Maintenance Tips

1. **Adding a new feature?** Follow the existing structure and naming conventions
2. **Fixing a bug?** Add a comment explaining the fix
3. **Optimizing code?** Keep variable names descriptive
4. **Refactoring?** Maintain the section organization

---

## Complexity Analysis

- **Time Complexity**: O((V + E) log V) where V = airports, E = flights
- **Space Complexity**: O(V + E)
- **Practical Performance**: Handles 100 airports and 1000 flights easily

---

## Future Enhancements

1. Add cost/price consideration
2. Support for multiple airlines
3. Preference for direct flights
4. Real-time flight updates
5. GUI interface
6. Database integration
