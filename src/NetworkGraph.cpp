#include "../include/NetworkGraph.h"
#include <iostream>
#include <queue>
#include <set>
#include <algorithm>
#include <climits>
#include <unordered_map>
#include <ostream>

NetworkGraph::NetworkGraph() {
    std::cout << "Intrava - Network Intrusion Visualizer initialized" << std::endl;
}

NetworkGraph::~NetworkGraph() {
    std::cout << "NetworkGraph destroyed" << std::endl;
}

int NetworkGraph::add_node(const std::string& ip_address, const std::string& hostname, int port, bool is_suspicious) {
    static int next_id = 0;
    int node_id = next_id++;
    
    nodes.emplace_back(ip_address, hostname, port, is_suspicious);
    ip_to_node_id[ip_address] = node_id;
    
    std::cout << "Added node: " << ip_address << " (" << hostname << ":" << port << ")";
    if (is_suspicious) {
        std::cout << " [SUSPICIOUS]";
    }
    std::cout << std::endl;
    
    return node_id;
}

void NetworkGraph::add_edge(int source_id, int dest_id, const std::string& protocol, int bytes, double timestamp) {
    edges.emplace_back(source_id, dest_id, protocol, bytes, timestamp);
    
    std::cout << "Added connection: Node " << source_id << " -> Node " << dest_id 
              << " [" << protocol << ", " << bytes << " bytes]" << std::endl;
}

const std::vector<NetworkNode>& NetworkGraph::get_nodes() const {
    return nodes;
}

const std::vector<NetworkEdge>& NetworkGraph::get_edges() const {
    return edges;
}

int NetworkGraph::find_node_by_ip(const std::string& ip_address) const {
    auto it = ip_to_node_id.find(ip_address);
    return (it != ip_to_node_id.end()) ? it->second : -1;
}

void NetworkGraph::clear() {
    nodes.clear();
    edges.clear();
    ip_to_node_id.clear();
    std::cout << "Network graph cleared" << std::endl;
}

void NetworkGraph::print_graph_stats() const {
    std::cout << "\n=== Network Graph Statistics ===" << std::endl;
    std::cout << "Total nodes: " << nodes.size() << std::endl;
    std::cout << "Total connections: " << edges.size() << std::endl;
    
    int suspicious_count = 0;
    for (const auto& node : nodes) {
        if (node.is_suspicious) {
            suspicious_count++;
        }
    }
    std::cout << "Suspicious nodes: " << suspicious_count << std::endl;
    std::cout << "================================" << std::endl;
}

void NetworkGraph::bfs_explore(const std::string& start_ip) const {
    std::cout << "\n=== BFS Exploration from " << start_ip << " ===" << std::endl;
    
    int start_id = find_node_by_ip(start_ip);
    if (start_id == -1) {
        std::cout << "Error: Node with IP " << start_ip << " not found!" << std::endl;
        return;
    }
    
    std::queue<int> node_queue;
    std::set<int> visited;
    
    node_queue.push(start_id);
    visited.insert(start_id);
    
    std::cout << "BFS traversal sequence:" << std::endl;
    
    while (!node_queue.empty()) {
        int current_id = node_queue.front();
        node_queue.pop();
        
        const NetworkNode& current_node = nodes[current_id];
        std::cout << "  -> " << current_node.ip_address << " (" << current_node.hostname << ":" << current_node.port << ")";
        if (current_node.is_suspicious) {
            std::cout << " [SUSPICIOUS]";
        }
        std::cout << std::endl;
        
        // Find all neighbors (both incoming and outgoing connections)
        for (const auto& edge : edges) {
            int neighbor_id = -1;
            
            // Check if current node is source
            if (edge.source_node_id == current_id) {
                neighbor_id = edge.dest_node_id;
            }
            // Check if current node is destination (for undirected exploration)
            else if (edge.dest_node_id == current_id) {
                neighbor_id = edge.source_node_id;
            }
            
            // Add neighbor to queue if not visited
            if (neighbor_id != -1 && visited.find(neighbor_id) == visited.end()) {
                node_queue.push(neighbor_id);
                visited.insert(neighbor_id);
            }
        }
    }
    
    std::cout << "Total reachable nodes: " << visited.size() << std::endl;
    std::cout << "========================================" << std::endl;
}

bool NetworkGraph::dfs_search(const std::string& start_ip, const std::string& target_ip, std::vector<std::string>& path) const {
    std::cout << "\n=== DFS Search from " << start_ip << " to " << target_ip << " ===" << std::endl;
    
    int start_id = find_node_by_ip(start_ip);
    int target_id = find_node_by_ip(target_ip);
    
    if (start_id == -1) {
        std::cout << "Error: Start node with IP " << start_ip << " not found!" << std::endl;
        return false;
    }
    
    if (target_id == -1) {
        std::cout << "Error: Target node with IP " << target_ip << " not found!" << std::endl;
        return false;
    }
    
    path.clear();
    std::set<int> visited;
    
    bool found = dfs_recursive(start_id, target_id, visited, path);
    
    if (found) {
        std::cout << "Path found (" << path.size() << " hops):" << std::endl;
        for (size_t i = 0; i < path.size(); ++i) {
            const NetworkNode& node = nodes[find_node_by_ip(path[i])];
            std::cout << "  " << (i + 1) << ". " << path[i] << " (" << node.hostname << ":" << node.port << ")";
            if (node.is_suspicious) {
                std::cout << " [SUSPICIOUS]";
            }
            std::cout << std::endl;
        }
    } else {
        std::cout << "No path found from " << start_ip << " to " << target_ip << std::endl;
    }
    
    std::cout << "========================================" << std::endl;
    return found;
}

bool NetworkGraph::dfs_recursive(int current_id, int target_id, std::set<int>& visited, std::vector<std::string>& path) const {
    if (current_id == target_id) {
        path.push_back(nodes[current_id].ip_address);
        return true;
    }
    
    visited.insert(current_id);
    path.push_back(nodes[current_id].ip_address);
    
    // Explore all neighbors
    for (const auto& edge : edges) {
        int neighbor_id = -1;
        
        // Check if current node is source
        if (edge.source_node_id == current_id) {
            neighbor_id = edge.dest_node_id;
        }
        // Check if current node is destination (for undirected search)
        else if (edge.dest_node_id == current_id) {
            neighbor_id = edge.source_node_id;
        }
        
        // Recursively search neighbor if not visited
        if (neighbor_id != -1 && visited.find(neighbor_id) == visited.end()) {
            if (dfs_recursive(neighbor_id, target_id, visited, path)) {
                return true;
            }
        }
    }
    
    // Backtrack if no path found through this node
    path.pop_back();
    return false;
}

bool NetworkGraph::dijkstra_shortest_path(const std::string& start_ip, const std::string& target_ip, std::vector<std::string>& path, double& total_cost) const {
    std::cout << "\n=== Dijkstra's Shortest Attack Path: " << start_ip << " to " << target_ip << " ===" << std::endl;
    
    int start_id = find_node_by_ip(start_ip);
    int target_id = find_node_by_ip(target_ip);
    
    if (start_id == -1) {
        std::cout << "Error: Start node with IP " << start_ip << " not found!" << std::endl;
        return false;
    }
    
    if (target_id == -1) {
        std::cout << "Error: Target node with IP " << target_ip << " not found!" << std::endl;
        return false;
    }
    
    // Priority queue: (distance, node_id)
    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<std::pair<double, int>>> pq;
    
    // Distance map and previous node tracking
    std::unordered_map<int, double> distances;
    std::unordered_map<int, int> previous;
    
    // Initialize distances to infinity
    for (size_t i = 0; i < nodes.size(); ++i) {
        distances[i] = INT_MAX;
    }
    
    distances[start_id] = 0.0;
    pq.push({0.0, start_id});
    
    while (!pq.empty()) {
        int current_id = pq.top().second;
        double current_distance = pq.top().first;
        pq.pop();
        
        // If we've found a shorter path already, skip
        if (current_distance > distances[current_id]) {
            continue;
        }
        
        // If we reached the target, reconstruct the path
        if (current_id == target_id) {
            path.clear();
            total_cost = distances[target_id];
            
            // Reconstruct path from target back to start
            int node = target_id;
            while (node != start_id) {
                path.insert(path.begin(), nodes[node].ip_address);
                node = previous[node];
            }
            path.insert(path.begin(), nodes[start_id].ip_address);
            
            // Display the shortest attack path
            std::cout << "Shortest attack path found (cost: " << total_cost << "):" << std::endl;
            for (size_t i = 0; i < path.size(); ++i) {
                const NetworkNode& node = nodes[find_node_by_ip(path[i])];
                std::cout << "  " << (i + 1) << ". " << path[i] << " (" << node.hostname << ":" << node.port << ")";
                if (node.is_suspicious) {
                    std::cout << " [SUSPICIOUS]";
                }
                std::cout << std::endl;
            }
            
            std::cout << "Total attack cost: " << total_cost << std::endl;
            std::cout << "========================================" << std::endl;
            return true;
        }
        
        // Explore neighbors
        for (const auto& edge : edges) {
            int neighbor_id = -1;
            double edge_cost = 1.0; // Default cost
            
            // Calculate edge cost based on protocol and suspicious nodes
            if (edge.source_node_id == current_id) {
                neighbor_id = edge.dest_node_id;
                // Higher cost for suspicious connections
                if (nodes[neighbor_id].is_suspicious) {
                    edge_cost = 10.0;
                } else if (edge.protocol == "SSH" || edge.protocol == "TELNET") {
                    edge_cost = 3.0; // Higher cost for remote access protocols
                } else if (edge.protocol == "HTTP" || edge.protocol == "HTTPS") {
                    edge_cost = 1.0; // Lower cost for web protocols
                } else {
                    edge_cost = 2.0; // Medium cost for other protocols
                }
            } else if (edge.dest_node_id == current_id) {
                neighbor_id = edge.source_node_id;
                // Same cost calculation for reverse direction
                if (nodes[neighbor_id].is_suspicious) {
                    edge_cost = 10.0;
                } else if (edge.protocol == "SSH" || edge.protocol == "TELNET") {
                    edge_cost = 3.0;
                } else if (edge.protocol == "HTTP" || edge.protocol == "HTTPS") {
                    edge_cost = 1.0;
                } else {
                    edge_cost = 2.0;
                }
            }
            
            if (neighbor_id != -1) {
                double new_distance = current_distance + edge_cost;
                
                if (new_distance < distances[neighbor_id]) {
                    distances[neighbor_id] = new_distance;
                    previous[neighbor_id] = current_id;
                    pq.push({new_distance, neighbor_id});
                }
            }
        }
    }
    
    std::cout << "No path found from " << start_ip << " to " << target_ip << std::endl;
    std::cout << "========================================" << std::endl;
    return false;
}
