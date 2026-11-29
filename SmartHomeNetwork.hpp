#pragma once
#include <vector>
#include <unodered_set>
class SmartHomeNetwork {
    private:
        int total_sensors;
        std::vector<std::vector<int>> connections;
    public:
        SmartHomeNetwork(int n);
        void build_network();
        std::unodered_set<int> simulate_attack(int hacked_sensor);
        void find_the_sorce(const std::unodered_set<int>& noisy_sensors);
}
