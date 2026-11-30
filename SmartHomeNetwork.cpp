#include "SmartHomeNetwork.hpp"
#include "queuea.hpp"
#include <iostream>
#include <random>
#include <algorithm>
#include <vector>

SmartHomeNetwork::SmartHomeNetwork(int n) {
    total_sensors = n;
    connections.resize(n);
    build_network();
}

void SmartHomeNetwork::build_network() {
    std::mt19937 random_generator(42);
    std::uniform_int_distribution<> random_neighbors_count(2, 3);

    for (int current_sensor = 0; current_sensor < total_sensors; ++current_sensor) {
        std::vector<int> all_other_sensors;
        for (int other_sensor = 0; other_sensor < total_sensors; ++other_sensor) {
            if (current_sensor != other_sensor) {
                all_other_sensors.push_back(other_sensor);
            }
        }
        
        std::shuffle(all_other_sensors.begin(), all_other_sensors.end(), random_generator);
        int number_of_neighbors = random_neighbors_count(random_generator);
        
        for (int i = 0; i < number_of_neighbors; ++i) {
            int new_neighbor = all_other_sensors[i];
            
            bool already_connected = false;
            for (int j = 0; j < connections[current_sensor].size(); ++j) {
                int existing_neighbor = connections[current_sensor][j];
                if (existing_neighbor == new_neighbor) {
                    already_connected = true;
                    break;
                }
            }
            
            if (already_connected == false) {
                connections[current_sensor].push_back(new_neighbor);
                connections[new_neighbor].push_back(current_sensor);
            }
        }
    }
}

std::unordered_set<int> SmartHomeNetwork::simulate_attack(int hacked_sensor) {
    std::unordered_set<int> noisy_sensors;
    noisy_sensors.insert(hacked_sensor);
    std::vector<int> list_of_neighbors = connections[hacked_sensor];
    
    for (int i = 0; i < list_of_neighbors.size(); ++i) {
        int current_neighbor = list_of_neighbors[i];
        noisy_sensors.insert(current_neighbor);
    }
    
    return noisy_sensors;
}

void SmartHomeNetwork::find_the_source(const std::unordered_set<int>& noisy_sensors) {
    int main_suspect = -1;
    int max_score = -1;
    
    for (auto i = noisy_sensors.begin(); i != noisy_sensors.end(); ++i) {
        int current_sensor = *i;
        int current_score = 0;
        std::vector<int> current_connections = connections[current_sensor];
        
        for (int j = 0; j < current_connections.size(); ++j) {
            int neighbor = current_connections[j];
            if (noisy_sensors.count(neighbor) > 0) {
                current_score += 1;
            }
        }
        
        if (current_score > max_score) {
            max_score = current_score;
            main_suspect = current_sensor;
        }
    }
    
    std::vector<bool> visited(total_sensors, false);
    QueueA bfs_queue;
    bfs_queue.push(static_cast<std::int64_t>(main_suspect));
    visited[main_suspect] = true;
    
    while (bfs_queue.is_empty() == false) {
        int current_sensor = static_cast<int>(bfs_queue.top());
        bfs_queue.pop();
        
        std::vector<int> current_connections = connections[current_sensor];
        
        for (int i = 0; i < current_connections.size(); ++i) {
            int neighbor = current_connections[i];
            if (visited[neighbor] == false) {
                visited[neighbor] = true;
                bfs_queue.push(static_cast<std::int64_t>(neighbor));
            }
        }
    }
    
    int noisy_found_sensors = 0;
    for (auto k = noisy_sensors.begin(); k != noisy_sensors.end(); ++k) {
        int sensor = *k;
        if (visited[sensor] == true) {
            noisy_found_sensors += 1;
        }
    }
    
    std::cout << "Investigation results" << std::endl;
    std::cout << "Noisy sensors: ";
    for (auto i = noisy_sensors.begin(); i != noisy_sensors.end(); ++i) {
        std::cout << *i << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Main suspect: sensor number " << main_suspect << std::endl;
    std::cout << "BFS checked " << noisy_found_sensors << " out of " << noisy_sensors.size() << std::endl;
    
    if (noisy_found_sensors == noisy_sensors.size()) {
        std::cout << "Disconnect sensor number " << main_suspect << std::endl;
    } else {
        std::cout << "Attack probably comes from another subnet" << std::endl;
    }
}
