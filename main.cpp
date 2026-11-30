#include <iostream>
#include <chrono>
#include "SmartHomeNetwork.hpp"

int main() {
    std::cout << "Smart home security simulator" << std::endl;
    SmartHomeNetwork network(20); 
    int hacked = 7;
    std::cout << "Attack on sensor number " << hacked << std::endl;
    auto noisy = network.simulate_attack(hacked);  
    auto start = std::chrono::high_resolution_clock::now();
    network.find_the_source(noisy);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;
    std::cout << "BFS execution time: " << duration.count() << " ms" << std::endl;
}                                                                       
