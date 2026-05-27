#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_AIRPORTS 100
#define MAX_FLIGHTS 1000
#define STOPOVER_TIME 40
#define AIRPORT_CODE_LENGTH 4
#define TIME_STRING_LENGTH 5
#define MINUTES_PER_HOUR 60
#define MINUTES_PER_DAY (24 * 60)
#define INF INT_MAX

typedef struct {
    char origin[AIRPORT_CODE_LENGTH];
    int departure;
    char destination[AIRPORT_CODE_LENGTH];
    int arrival;
} Flight;

typedef struct {
    char code[AIRPORT_CODE_LENGTH];
    int total_travel_time;
    int arrival_time;īī
    int departure_time;
    char previous_airport[AIRPORT_CODE_LENGTH];
    int is_visited;
} Airport;

typedef struct {
    char airport[AIRPORT_CODE_LENGTH];
    int arrival;
    int departure;
    int layover;
} JourneyStop;

int timeStringToMinutes(const char *time_string) {
    int hours = (time_string[0] - '0') * 10 + (time_string[1] - '0');
    int minutes = (time_string[2] - '0') * 10 + (time_string[3] - '0');
    return hours * MINUTES_PER_HOUR + minutes;
}

void minutesToTimeString(int total_minutes, char *time_string) {
    total_minutes = total_minutes % MINUTES_PER_DAY;
    
    int hours = total_minutes / MINUTES_PER_HOUR;
    int minutes = total_minutes % MINUTES_PER_HOUR;
    
    sprintf(time_string, "%02d%02d", hours, minutes);
}

int findAirportIndexByCode(Airport *airports, int airport_count, const char *airport_code) {
    for (int i = 0; i < airport_count; i++) {
        if (strcmp(airports[i].code, airport_code) == 0) {
            return i;
        }
    }
    return -1;
}

int findUnvisitedAirportWithMinTime(Airport *airports, int airport_count) {
    int min_airport_index = -1;
    int min_travel_time = INF;
    
    for (int i = 0; i < airport_count; i++) {
        if (!airports[i].is_visited && airports[i].total_travel_time < min_travel_time) {
            min_travel_time = airports[i].total_travel_time;
            min_airport_index = i;
        }
    }
    
    return min_airport_index;
}

Flight* findBestAvailableFlight(Flight *flights, int flight_count, 
                                const char *origin_airport, 
                                const char *destination_airport, 
                                int earliest_departure_time) {
    Flight *best_flight = NULL;
    int earliest_arrival = INF;
    
    for (int i = 0; i < flight_count; i++) {
        int is_correct_route = (strcmp(flights[i].origin, origin_airport) == 0 && 
                               strcmp(flights[i].destination, destination_airport) == 0);
        int departs_in_time = (flights[i].departure >= earliest_departure_time);
        
        if (is_correct_route && departs_in_time) {
            if (flights[i].arrival < earliest_arrival) {
                earliest_arrival = flights[i].arrival;
                best_flight = &flights[i];
            }
        }
    }
    
    return best_flight;
}

void dijkstraFlightScheduling(Flight *flights, int flight_count, 
                              Airport *airports, int airport_count, 
                              const char *source_airport_code, 
                              int start_time_minutes) {
    
    for (int i = 0; i < airport_count; i++) {
        airports[i].total_travel_time = INF;
        airports[i].arrival_time = -1;
        airports[i].departure_time = -1;
        airports[i].is_visited = 0;
        strcpy(airports[i].previous_airport, "");
    }
    
    int source_airport_index = findAirportIndexByCode(airports, airport_count, source_airport_code);
    if (source_airport_index == -1) {
        printf("ERROR: Source airport '%s' not found in database\n", source_airport_code);
        return;
    }
    
    airports[source_airport_index].total_travel_time = 0;
    airports[source_airport_index].departure_time = start_time_minutes;
    airports[source_airport_index].arrival_time = start_time_minutes;
    
    for (int iteration = 0; iteration < airport_count; iteration++) {
        int current_airport_index = findUnvisitedAirportWithMinTime(airports, airport_count);
        
        if (current_airport_index == -1) {
            break;
        }
        
        airports[current_airport_index].is_visited = 1;
        
        if (airports[current_airport_index].total_travel_time == INF) {
            continue;
        }
        
        for (int flight_idx = 0; flight_idx < flight_count; flight_idx++) {
            if (strcmp(flights[flight_idx].origin, airports[current_airport_index].code) != 0) {
                continue;
            }
            
            int destination_airport_index = findAirportIndexByCode(airports, airport_count, 
                                                                   flights[flight_idx].destination);
            
            if (destination_airport_index == -1 || airports[destination_airport_index].is_visited) {
                continue;
            }
            
            int departure_time_from_current = airports[current_airport_index].arrival_time;
            
            if (current_airport_index != source_airport_index) {
                departure_time_from_current += STOPOVER_TIME;
            }
            
            Flight *best_available_flight = findBestAvailableFlight(flights, flight_count,
                                                                    airports[current_airport_index].code,
                                                                    flights[flight_idx].destination,
                                                                    departure_time_from_current);
            
            if (best_available_flight == NULL) {
                continue;
            }
            
            int flight_duration = best_available_flight->arrival - best_available_flight->departure;
            int new_total_travel_time = airports[current_airport_index].total_travel_time + flight_duration;
            
            if (current_airport_index != source_airport_index) {
                new_total_travel_time += STOPOVER_TIME;
            }
            
            if (new_total_travel_time < airports[destination_airport_index].total_travel_time) {
                airports[destination_airport_index].total_travel_time = new_total_travel_time;
                airports[destination_airport_index].arrival_time = best_available_flight->arrival;
                airports[destination_airport_index].departure_time = best_available_flight->departure;
                strcpy(airports[destination_airport_index].previous_airport, 
                       airports[current_airport_index].code);
            }
        }
    }
}

void displayJourneyDetails(Airport *airports, int airport_count, 
                          const char *source_airport_code, 
                          const char *destination_airport_code) {
    
    int destination_index = findAirportIndexByCode(airports, airport_count, destination_airport_code);
    
    if (destination_index == -1) {
        printf("ERROR: Destination airport '%s' not found\n", destination_airport_code);
        return;
    }
    
    if (airports[destination_index].total_travel_time == INF) {
        printf("\n❌ No path found from %s to %s\n", source_airport_code, destination_airport_code);
        return;
    }
    
    char journey_path[MAX_AIRPORTS][AIRPORT_CODE_LENGTH];
    int path_length = 0;
    int current_index = destination_index;
    
    while (current_index != -1) {
        strcpy(journey_path[path_length++], airports[current_index].code);
        
        if (strlen(airports[current_index].previous_airport) == 0) {
            break;
        }
        
        current_index = findAirportIndexByCode(airports, airport_count, 
                                             airports[current_index].previous_airport);
    }
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║ Journey from %s to %s\n", source_airport_code, destination_airport_code);
    printf("║ Total Travel Time: %d minutes (%.1f hours)\n", 
           airports[destination_index].total_travel_time,
           airports[destination_index].total_travel_time / 60.0);
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    printf("\n%-12s %-12s %-12s %-12s\n", "Airport", "Arrival", "Departure", "Layover");
    printf("%-12s %-12s %-12s %-12s\n", "--------", "-------", "---------", "-------");
    
    for (int i = path_length - 1; i >= 0; i--) {
        int airport_index = findAirportIndexByCode(airports, airport_count, journey_path[i]);
        char arrival_time_str[TIME_STRING_LENGTH];
        char departure_time_str[TIME_STRING_LENGTH];
        
        if (i == path_length - 1) {
            minutesToTimeString(airports[airport_index].departure_time, departure_time_str);
            printf("%-12s %-12s %-12s %-12s\n", 
                   journey_path[i], "-", departure_time_str, "-");
        } 
        else if (i == 0) {
            minutesToTimeString(airports[airport_index].arrival_time, arrival_time_str);
            printf("%-12s %-12s %-12s %-12s\n", 
                   journey_path[i], arrival_time_str, "-", "-");
        } 
        else {
            minutesToTimeString(airports[airport_index].arrival_time, arrival_time_str);
            minutesToTimeString(airports[airport_index].departure_time, departure_time_str);
            printf("%-12s %-12s %-12s %-12d min\n", 
                   journey_path[i], arrival_time_str, departure_time_str, STOPOVER_TIME);
        }
    }
    printf("\n");
}

int main() {
    FILE *input_file;
    char input_filename[100];
    Flight flights[MAX_FLIGHTS];
    Airport airports[MAX_AIRPORTS];
    int flight_count = 0;
    int airport_count = 0;
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║     FLIGHT SCHEDULING SYSTEM - DIJKSTRA'S ALGORITHM           ║\n");
    printf("║     Find the shortest travel time between airports            ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    printf("📁 Enter input file name (e.g., flights.txt): ");
    scanf("%s", input_filename);
    
    input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        printf("❌ ERROR: Cannot open file '%s'\n", input_filename);
        return 1;
    }
    
    printf("📖 Reading flight data...\n");
    
    char origin_code[AIRPORT_CODE_LENGTH];
    char destination_code[AIRPORT_CODE_LENGTH];
    char departure_time_str[TIME_STRING_LENGTH];
    char arrival_time_str[TIME_STRING_LENGTH];
    
    while (fscanf(input_file, "%s %s %s %s", 
                  origin_code, departure_time_str, 
                  destination_code, arrival_time_str) == 4) {
        
        strcpy(flights[flight_count].origin, origin_code);
        strcpy(flights[flight_count].destination, destination_code);
        flights[flight_count].departure = timeStringToMinutes(departure_time_str);
        flights[flight_count].arrival = timeStringToMinutes(arrival_time_str);
        
        if (flights[flight_count].arrival < flights[flight_count].departure) {
            flights[flight_count].arrival += MINUTES_PER_DAY;
        }
        
        flight_count++;
    }
    fclose(input_file);
    
    printf("✓ Loaded %d flights\n", flight_count);
    
    printf("🏢 Extracting airport list...\n");
    
    for (int i = 0; i < flight_count; i++) {
        if (findAirportIndexByCode(airports, airport_count, flights[i].origin) == -1) {
            strcpy(airports[airport_count].code, flights[i].origin);
            airport_count++;
        }
        
        if (findAirportIndexByCode(airports, airport_count, flights[i].destination) == -1) {
            strcpy(airports[airport_count].code, flights[i].destination);
            airport_count++;
        }
    }
    
    printf("✓ Found %d unique airports\n", airport_count);
    
    printf("\n");
    char source_airport[AIRPORT_CODE_LENGTH];
    char start_time_str[TIME_STRING_LENGTH];
    
    printf("✈️  Enter source airport code (e.g., TEZ): ");
    scanf("%s", source_airport);
    
    printf("🕐 Enter start time in HHMM format (e.g., 0600): ");
    scanf("%s", start_time_str);
    
    int start_time_minutes = timeStringToMinutes(start_time_str);
    
    printf("\n⏳ Computing shortest paths using Dijkstra's algorithm...\n");
    dijkstraFlightScheduling(flights, flight_count, airports, airport_count, 
                            source_airport, start_time_minutes);
    printf("✓ Computation complete!\n");
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║ SHORTEST PATHS FROM %s (Departing at %s)                    ║\n", 
           source_airport, start_time_str);
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    for (int i = 0; i < airport_count; i++) {
        if (strcmp(airports[i].code, source_airport) != 0) {
            displayJourneyDetails(airports, airport_count, source_airport, airports[i].code);
        }
    }
    
    printf("\n✓ Program completed successfully!\n\n");
    
    return 0;
}
