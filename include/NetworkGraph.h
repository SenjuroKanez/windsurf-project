#ifndef NETWORK_GRAPH_H
#define NETWORK_GRAPH_H

#include <vector>
#include <string>
#include <map>
#include <queue>
#include <set>

struct NetworkNode {
    std::string ip_address;
    std::string hostname;
    int port;
    bool is_suspicious;
    
    NetworkNode(const std::string& ip, const std::string& host, int p, bool suspicious = false)
        : ip_address(ip), hostname(host), port(p), is_suspicious(suspicious) {}
};

struct NetworkEdge {
    int source_node_id;
    int dest_node_id;
    std::string protocol;
    int bytes_transferred;
    double timestamp;
    
    NetworkEdge(int src, int dst, const std::string& proto, int bytes, double time)
        : source_node_id(src), dest_node_id(dst), protocol(proto), bytes_transferred(bytes), timestamp(time) {}
};

class NetworkGraph {
private:
    std::vector<NetworkNode> nodes;
    std::vector<NetworkEdge> edges;
    std::map<std::string, int> ip_to_node_id;
    
public:
    NetworkGraph();
    ~NetworkGraph();
    
    int add_node(const std::string& ip_address, const std::string& hostname, int port, bool is_suspicious = false);
    void add_edge(int source_id, int dest_id, const std::string& protocol, int bytes, double timestamp);
    
    const std::vector<NetworkNode>& get_nodes() const;
    const std::vector<NetworkEdge>& get_edges() const;
    
    int find_node_by_ip(const std::string& ip_address) const;
    void clear();
    
    void print_graph_stats() const;
    std::vector<std::string> bfs_explore(const std::string& start_ip) const;
    bool dfs_search(const std::string& start_ip, const std::string& target_ip, std::vector<std::string>& path) const;
    bool dijkstra_shortest_path(const std::string& start_ip, const std::string& target_ip, std::vector<std::string>& path, double& total_cost) const;

private:
    bool dfs_recursive(int current_id, int target_id, std::set<int>& visited, std::vector<std::string>& path) const;
};

#endif // NETWORK_GRAPH_H
