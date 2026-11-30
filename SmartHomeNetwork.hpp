#pragma once
#include <vector>
#include <unordered_set>
class SmartHomeNetwork {
private:
    int total_sensors;
    std::vector<std::vector<int>> connections;
public:
    SmartHomeNetwork(int n);
    void build_network();
    std::unordered_set<int> simulate_attack(int hacked_sensor);
    void find_the_source(const std::unordered_set<int>& noisy_sensors);
};
