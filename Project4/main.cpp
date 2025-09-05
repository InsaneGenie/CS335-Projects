#include "Graph.hpp"
#include <iostream>
int main(){
    std::string filename = "sm_flights.txt";
    Graph graph = VertexCover::readFromFile(filename);
    for (const auto& [vertex, neighbors] : graph) {
            std::cout << vertex << " is connected to: ";
            for (const auto& neighbor : neighbors) {
                std::cout << neighbor << " ";
            }
            std::cout << std::endl;
        }
    Neighbors neighbors = VertexCover::cover_graph(graph);
    for (const auto& neighbor: neighbors){
        std::cout << neighbor << std::endl;
    }
}