#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include "../include/NetworkGraph.h"

class Visualizer {
public:
    static const std::string RED;
    static const std::string GREEN;
    static const std::string YELLOW;
    static const std::string BLUE;
    static const std::string RESET;
    
    static void print_network_status(const NetworkGraph& graph) {
        std::cout << "\n" << BLUE << "=== NETWORK STATUS VISUALIZATION ===" << RESET << std::endl;
        
        const auto& nodes = graph.get_nodes();
        const auto& edges = graph.get_edges();
        
        std::cout << "\n" << "Nodes:" << std::endl;
        for (size_t i = 0; i < nodes.size(); ++i) {
            const auto& node = nodes[i];
            std::string color = node.is_suspicious ? RED : GREEN;
            std::string status = node.is_suspicious ? "COMPROMISED" : "SECURE";
            
            std::cout << "  [" << i << "] " << color << node.ip_address << " (" << node.hostname << ":" << node.port << ") - " 
                      << status << RESET << std::endl;
        }
        
        std::cout << "\nConnections:" << std::endl;
        for (const auto& edge : edges) {
            const auto& source = nodes[edge.source_node_id];
            const auto& dest = nodes[edge.dest_node_id];
            
            std::string source_color = source.is_suspicious ? RED : GREEN;
            std::string dest_color = dest.is_suspicious ? RED : GREEN;
            
            std::cout << "  " << source_color << "[" << edge.source_node_id << "] " << source.ip_address << RESET 
                      << " -> " << dest_color << "[" << edge.dest_node_id << "] " << dest.ip_address << RESET 
                      << " [" << edge.protocol << ", " << edge.bytes_transferred << " bytes]" << std::endl;
        }
        
        std::cout << "\n" << BLUE << "=====================================" << RESET << std::endl;
    }
    
    static void print_attack_chain(const std::vector<std::string>& path, const NetworkGraph& graph) {
        std::cout << "\n" << YELLOW << "=== ATTACK CHAIN VISUALIZATION ===" << RESET << std::endl;
        
        if (path.empty()) {
            std::cout << RED << "No attack path found!" << RESET << std::endl;
            std::cout << YELLOW << "=====================================" << RESET << std::endl;
            return;
        }
        
        std::cout << "Attack Chain: ";
        
        for (size_t i = 0; i < path.size(); ++i) {
            int node_id = graph.find_node_by_ip(path[i]);
            const auto& node = graph.get_nodes()[node_id];
            std::string color = node.is_suspicious ? RED : GREEN;
            
            std::cout << color << "[" << node_id << "] " << path[i] << RESET;
            
            if (i < path.size() - 1) {
                std::cout << " " << YELLOW << "->" << RESET << " ";
            }
        }
        
        std::cout << std::endl;
        
        // Detailed attack chain analysis
        std::cout << "\nDetailed Analysis:" << std::endl;
        for (size_t i = 0; i < path.size(); ++i) {
            int node_id = graph.find_node_by_ip(path[i]);
            const auto& node = graph.get_nodes()[node_id];
            std::string color = node.is_suspicious ? RED : GREEN;
            std::string status = node.is_suspicious ? "COMPROMISED" : "SECURE";
            
            std::cout << "  Step " << (i + 1) << ": " << color << node.ip_address << " (" << node.hostname << ":" 
                      << node.port << ") - " << status << RESET << std::endl;
        }
        
        std::cout << YELLOW << "=====================================" << RESET << std::endl;
    }
    
    static void print_security_summary(const NetworkGraph& graph) {
        std::cout << "\n" << BLUE << "=== SECURITY SUMMARY ===" << RESET << std::endl;
        
        const auto& nodes = graph.get_nodes();
        int secure_count = 0;
        int compromised_count = 0;
        
        for (const auto& node : nodes) {
            if (node.is_suspicious) {
                compromised_count++;
            } else {
                secure_count++;
            }
        }
        
        std::cout << GREEN << "Secure Nodes: " << secure_count << RESET << std::endl;
        std::cout << RED << "Compromised Nodes: " << compromised_count << RESET << std::endl;
        
        double security_percentage = (double)secure_count / nodes.size() * 100.0;
        std::string overall_color = security_percentage >= 75.0 ? GREEN : (security_percentage >= 50.0 ? YELLOW : RED);
        std::string overall_status = security_percentage >= 75.0 ? "GOOD" : (security_percentage >= 50.0 ? "WARNING" : "CRITICAL");
        
        std::cout << "Overall Security: " << overall_color << overall_status << " (" << security_percentage << "%)" << RESET << std::endl;
        std::cout << BLUE << "=========================" << RESET << std::endl;
    }
};

const std::string Visualizer::RED = "\033[31m";
const std::string Visualizer::GREEN = "\033[32m";
const std::string Visualizer::YELLOW = "\033[33m";
const std::string Visualizer::BLUE = "\033[34m";
const std::string Visualizer::RESET = "\033[0m";

void print_menu() {
    std::cout << "\n" << Visualizer::BLUE << "=== INTRAVA - NETWORK INTRUSION VISUALIZER ===" << Visualizer::RESET << std::endl;
    std::cout << Visualizer::GREEN << "1." << Visualizer::RESET << " Add Network Node" << std::endl;
    std::cout << Visualizer::GREEN << "2." << Visualizer::RESET << " Add Connection (Edge)" << std::endl;
    std::cout << Visualizer::GREEN << "3." << Visualizer::RESET << " Set Intrusion Starting Point" << std::endl;
    std::cout << Visualizer::GREEN << "4." << Visualizer::RESET << " Set Critical Asset Target" << std::endl;
    std::cout << Visualizer::GREEN << "5." << Visualizer::RESET << " Run BFS Exploration" << std::endl;
    std::cout << Visualizer::GREEN << "6." << Visualizer::RESET << " Run DFS Path Finding" << std::endl;
    std::cout << Visualizer::GREEN << "7." << Visualizer::RESET << " Run Dijkstra's Shortest Attack Path" << std::endl;
    std::cout << Visualizer::GREEN << "8." << Visualizer::RESET << " Display Network Status" << std::endl;
    std::cout << Visualizer::GREEN << "9." << Visualizer::RESET << " Display Security Summary" << std::endl;
    std::cout << Visualizer::RED << "0." << Visualizer::RESET << " Exit" << std::endl;
    std::cout << Visualizer::BLUE << "================================================" << Visualizer::RESET << std::endl;
    std::cout << "Enter your choice: ";
}

void clear_input_buffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string get_user_input(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

int get_integer_input(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clear_input_buffer();
            return value;
        } else {
            std::cout << Visualizer::RED << "Invalid input. Please enter a number." << Visualizer::RESET << std::endl;
            clear_input_buffer();
        }
    }
}

bool get_yes_no_input(const std::string& prompt) {
    std::string input;
    while (true) {
        input = get_user_input(prompt + " (y/n): ");
        if (input == "y" || input == "Y" || input == "yes" || input == "YES") {
            return true;
        } else if (input == "n" || input == "N" || input == "no" || input == "NO") {
            return false;
        } else {
            std::cout << Visualizer::RED << "Please enter 'y' or 'n'." << Visualizer::RESET << std::endl;
        }
    }
}

void add_network_node(NetworkGraph& graph) {
    std::cout << "\n" << Visualizer::YELLOW << "--- Add Network Node ---" << Visualizer::RESET << std::endl;
    
    std::string ip = get_user_input("Enter IP address: ");
    std::string hostname = get_user_input("Enter hostname: ");
    int port = get_integer_input("Enter port number: ");
    bool suspicious = get_yes_no_input("Is this node suspicious?");
    
    graph.add_node(ip, hostname, port, suspicious);
    std::cout << Visualizer::GREEN << "Node added successfully!" << Visualizer::RESET << std::endl;
}

void add_connection(NetworkGraph& graph) {
    std::cout << "\n" << Visualizer::YELLOW << "--- Add Connection ---" << Visualizer::RESET << std::endl;
    
    std::string source_ip = get_user_input("Enter source IP address: ");
    std::string dest_ip = get_user_input("Enter destination IP address: ");
    std::string protocol = get_user_input("Enter protocol (HTTP/SSH/MySQL/etc.): ");
    int bytes = get_integer_input("Enter bytes transferred: ");
    
    int source_id = graph.find_node_by_ip(source_ip);
    int dest_id = graph.find_node_by_ip(dest_ip);
    
    if (source_id == -1) {
        std::cout << Visualizer::RED << "Source node not found!" << Visualizer::RESET << std::endl;
        return;
    }
    
    if (dest_id == -1) {
        std::cout << Visualizer::RED << "Destination node not found!" << Visualizer::RESET << std::endl;
        return;
    }
    
    graph.add_edge(source_id, dest_id, protocol, bytes, 0.0);
    std::cout << Visualizer::GREEN << "Connection added successfully!" << Visualizer::RESET << std::endl;
}

std::string select_node_ip(const NetworkGraph& graph, const std::string& prompt) {
    const auto& nodes = graph.get_nodes();
    if (nodes.empty()) {
        std::cout << Visualizer::RED << "No nodes available!" << Visualizer::RESET << std::endl;
        return "";
    }
    
    std::cout << "\n" << Visualizer::BLUE << "Available Nodes:" << Visualizer::RESET << std::endl;
    for (size_t i = 0; i < nodes.size(); ++i) {
        std::string color = nodes[i].is_suspicious ? Visualizer::RED : Visualizer::GREEN;
        std::cout << "  " << (i + 1) << ". " << color << nodes[i].ip_address << " (" << nodes[i].hostname << ")" << Visualizer::RESET << std::endl;
    }
    
    int choice;
    while (true) {
        choice = get_integer_input(prompt + " (1-" + std::to_string(nodes.size()) + "): ");
        if (choice >= 1 && choice <= static_cast<int>(nodes.size())) {
            return nodes[choice - 1].ip_address;
        } else {
            std::cout << Visualizer::RED << "Invalid choice. Please try again." << Visualizer::RESET << std::endl;
        }
    }
}

void run_bfs_simulation(NetworkGraph& graph, const std::string& start_ip) {
    if (start_ip.empty()) {
        std::cout << Visualizer::RED << "Please set a starting point first!" << Visualizer::RESET << std::endl;
        return;
    }
    
    std::cout << "\n" << Visualizer::YELLOW << "--- Running BFS Exploration ---" << Visualizer::RESET << std::endl;
    graph.bfs_explore(start_ip);
}

void run_dfs_simulation(NetworkGraph& graph, const std::string& start_ip, const std::string& target_ip) {
    if (start_ip.empty()) {
        std::cout << Visualizer::RED << "Please set a starting point first!" << Visualizer::RESET << std::endl;
        return;
    }
    
    if (target_ip.empty()) {
        std::cout << Visualizer::RED << "Please set a critical asset target first!" << Visualizer::RESET << std::endl;
        return;
    }
    
    std::cout << "\n" << Visualizer::YELLOW << "--- Running DFS Path Finding ---" << Visualizer::RESET << std::endl;
    std::vector<std::string> path;
    bool found = graph.dfs_search(start_ip, target_ip, path);
    
    if (found) {
        Visualizer::print_attack_chain(path, graph);
        std::cout << Visualizer::RED << "SECURITY ALERT: Attack path detected!" << Visualizer::RESET << std::endl;
    }
}

void run_dijkstra_simulation(NetworkGraph& graph, const std::string& start_ip, const std::string& target_ip) {
    if (start_ip.empty()) {
        std::cout << Visualizer::RED << "Please set a starting point first!" << Visualizer::RESET << std::endl;
        return;
    }
    
    if (target_ip.empty()) {
        std::cout << Visualizer::RED << "Please set a critical asset target first!" << Visualizer::RESET << std::endl;
        return;
    }
    
    std::cout << "\n" << Visualizer::YELLOW << "--- Running Dijkstra's Shortest Attack Path ---" << Visualizer::RESET << std::endl;
    std::vector<std::string> path;
    double cost;
    bool found = graph.dijkstra_shortest_path(start_ip, target_ip, path, cost);
    
    if (found) {
        Visualizer::print_attack_chain(path, graph);
        std::cout << Visualizer::RED << "THREAT ASSESSMENT: Shortest attack path identified!" << Visualizer::RESET << std::endl;
        std::cout << "Recommendation: Secure this path immediately." << std::endl;
    }
}

int main() {
    std::cout << Visualizer::BLUE << "Starting Intrava - Network Intrusion Visualizer" << Visualizer::RESET << std::endl;
    std::cout << Visualizer::BLUE << "==============================================" << Visualizer::RESET << std::endl;
    
    NetworkGraph graph;
    std::string start_ip = "";
    std::string target_ip = "";
    
    // Add sample network nodes for demonstration
    std::cout << Visualizer::YELLOW << "Loading sample network..." << Visualizer::RESET << std::endl;
    graph.add_node("192.168.1.100", "web-server", 80, false);
    graph.add_node("192.168.1.101", "db-server", 3306, false);
    graph.add_node("192.168.1.50", "client-1", 0, false);
    graph.add_node("10.0.0.254", "unknown-host", 22, true);
    
    // Add sample connections
    graph.add_edge(0, 1, "MySQL", 512, 0.5);
    graph.add_edge(2, 0, "HTTP", 1024, 0.0);
    graph.add_edge(3, 0, "SSH", 256, 1.0);
    
    std::cout << Visualizer::GREEN << "Sample network loaded!" << Visualizer::RESET << std::endl;
    
    int choice;
    while (true) {
        print_menu();
        std::cin >> choice;
        clear_input_buffer();
        
        switch (choice) {
            case 1:
                add_network_node(graph);
                break;
                
            case 2:
                add_connection(graph);
                break;
                
            case 3:
                start_ip = select_node_ip(graph, "Select intrusion starting point");
                if (!start_ip.empty()) {
                    std::cout << Visualizer::GREEN << "Starting point set to: " << start_ip << Visualizer::RESET << std::endl;
                }
                break;
                
            case 4:
                target_ip = select_node_ip(graph, "Select critical asset target");
                if (!target_ip.empty()) {
                    std::cout << Visualizer::GREEN << "Critical asset target set to: " << target_ip << Visualizer::RESET << std::endl;
                }
                break;
                
            case 5:
                run_bfs_simulation(graph, start_ip);
                break;
                
            case 6:
                run_dfs_simulation(graph, start_ip, target_ip);
                break;
                
            case 7:
                run_dijkstra_simulation(graph, start_ip, target_ip);
                break;
                
            case 8:
                Visualizer::print_network_status(graph);
                break;
                
            case 9:
                Visualizer::print_security_summary(graph);
                break;
                
            case 0:
                std::cout << Visualizer::BLUE << "Thank you for using Intrava!" << Visualizer::RESET << std::endl;
                return 0;
                
            default:
                std::cout << Visualizer::RED << "Invalid choice. Please try again." << Visualizer::RESET << std::endl;
                break;
        }
        
        // Show current configuration
        if (!start_ip.empty() || !target_ip.empty()) {
            std::cout << "\n" << Visualizer::YELLOW << "Current Configuration:" << Visualizer::RESET << std::endl;
            if (!start_ip.empty()) {
                std::cout << "  Starting Point: " << Visualizer::GREEN << start_ip << Visualizer::RESET << std::endl;
            }
            if (!target_ip.empty()) {
                std::cout << "  Critical Asset: " << Visualizer::RED << target_ip << Visualizer::RESET << std::endl;
            }
        }
        
        std::cout << "\n" << Visualizer::BLUE << "Press Enter to continue..." << Visualizer::RESET;
        std::cin.get();
    }
    
    return 0;
}
