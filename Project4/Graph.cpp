#include "Graph.hpp"
#include <fstream>
#include <sstream>

/**
* @brief Reads the contents of a flight table
* as specified by the filename, into an undirected
* Graph.
* 
* @param filename (a const. string reference) The filename of the file to be read 
* @return (Graph) The resultant Graph object described by the file's contents.
*
* @throws (std::runtime_error) If the file cannot be opened for some reason (eg. using fin.fail())
*/
Graph VertexCover::readFromFile(const std::string& filename) {
    std::ifstream fin(filename);

    // Check if file opened successfully
    if (!fin.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }

    Graph graph;
    std::string line;

    // Process each line of the file
    while (std::getline(fin, line)) {
        std::istringstream iss(line);
        std::string token;
        std::string departure, destination;

        // Skip tokens until first '-'
        while (iss >> token && token != "-") {}
        if (!(iss >> departure)) continue;  // Safely read departure

        // Skip tokens until second '-'
        while (iss >> token && token != "-") {}
        if (!(iss >> destination)) continue;  // Safely read destination

        // Add connections in both directions
        graph[departure].insert(destination);
        graph[destination].insert(departure);
    }

    return graph;
}
/**
 * @brief Generates a sub-optimal minimumum vertex cover
 * by repeatedly choosing the largest degree vertex, removing 
 * it & its edges from the Grpah & adding it to the cover set.
 *
 * @param g (Graph) The graph object 
 * for which to generate a vertex cover. 
 * NOTE: This is NOT a const. reference
 *
 * @return (std::unordered_set<Vertex>) The set of vertices 
 * that forms a vertex cover of the graph.
 */
std::unordered_set<Vertex> VertexCover::cover_graph(Graph graph) {
    std::unordered_set<Vertex> coverSet;

    while (true) {
        Vertex highestDegreeVertex;
        size_t highestDegree = 0;

        // Find the vertex with the most neighbors (highest degree)
        for (const auto& [vertex, neighbors] : graph) {
            if (neighbors.size() > highestDegree) {
                highestDegreeVertex = vertex;
                highestDegree = neighbors.size();
            }
        }

        // If no more edges (all degrees are 0), we're done
        if (highestDegree == 0) {
            break;
        }

        // Add the chosen vertex to the cover set
        coverSet.insert(highestDegreeVertex);

        // Remove this vertex from all of its neighbors' lists
        for (const Vertex& neighbor : graph[highestDegreeVertex]) {
            graph[neighbor].erase(highestDegreeVertex);
        }

        // Remove the vertex itself from the graph
        graph.erase(highestDegreeVertex);
    }

    return coverSet;
}