# INTRAVA - Network Intrusion Visualizer

**Group TTP**  
*Members: M.Umer shahzad, M.Mohsin, Hassan Ali, and Malik Shahzaib*

## Overview

INTRAVA is a network intrusion detection and visualization tool built in C++ that helps security professionals analyze network topologies, identify potential attack paths, and assess security vulnerabilities through advanced graph algorithms and real-time visualization.

## Features

- **Interactive Network Building**: Dynamically add nodes and connections to model your network infrastructure
- **Multiple Pathfinding Algorithms**: BFS exploration, DFS path finding, and Dijkstra's shortest attack path
- **Real-time Visualization**: Color-coded network status and attack path display
- **Security Assessment**: Automatic threat detection and risk evaluation
- **Interactive Menu System**: User-friendly command-line interface

## Installation & Compilation

### Prerequisites

- C++17 compatible compiler (g++, clang++)
- Make utility
- Terminal with ANSI color support

### Compilation

1. Clone or download the project files
2. Navigate to the project directory
3. Compile using the Makefile:

```bash
# Compile the project
make

# Or compile and run immediately
make run

# For debug build
make debug

# Clean build artifacts
make clean

# View all available commands
make help
```

The executable will be created in the `bin/` directory as `intrava`.

## Usage

### Running the Application

```bash
# If compiled with make run
./bin/intrava

# Or run directly
make run
```

### Interactive Menu Options

1. **Add Network Node** - Create new network nodes with IP, hostname, port, and security status
2. **Add Connection** - Establish connections between nodes with protocol and data transfer info
3. **Set Intrusion Starting Point** - Select the origin point for attack simulations
4. **Set Critical Asset Target** - Choose high-value targets for pathfinding
5. **Run BFS Exploration** - Discover all reachable nodes from starting point
6. **Run DFS Path Finding** - Find specific paths between nodes
7. **Run Dijkstra's Shortest Attack Path** - Calculate optimal attack routes with weighted costs
8. **Display Network Status** - View complete network topology
9. **Display Security Summary** - Overall security assessment
0. **Exit** - Close the application

## Color-Coded Output Interpretation

### Node Status Colors
- 🔴 **Red (`\033[31m`)**: **COMPROMISED** - Suspicious or potentially breached nodes
- 🟢 **Green (`\033[32m`)**: **SECURE** - Safe and trusted network nodes

### Interface Colors
- 🟡 **Yellow (`\033[33m`)**: Warnings, attack paths, and important notifications
- 🔵 **Blue (`\033[34m`)**: Headers, menus, and informational text
- ⚪ **Reset (`\033[0m`)**: Returns terminal to default color (applied after every colored output)

### Attack Path Visualization
Attack paths are displayed in the format:
```
[Node 0] 192.168.1.50 -> [Node 1] 192.168.1.100 -> [Node 3] 10.0.0.254
```

Each node is color-coded based on its security status, making it easy to identify potential security risks at a glance.

## Data Structures & Algorithms

### Core Data Structures

#### Adjacency Lists
- **Implementation**: Custom adjacency list using `std::vector<NetworkEdge>` for each node
- **Purpose**: Efficient representation of network topology
- **Benefits**: 
  - Memory efficient for sparse networks
  - Fast neighbor traversal
  - Dynamic size adjustment

#### Queues
- **Implementation**: `std::queue` for BFS traversal
- **Purpose**: Level-order exploration of network nodes
- **Applications**:
  - Breadth-First Search for network discovery
  - Finding shortest path in unweighted graphs
  - Systematic node visitation

#### Priority Queues
- **Implementation**: `std::priority_queue` with custom comparator
- **Purpose**: Dijkstra's algorithm for weighted shortest path finding
- **Applications**:
  - Calculating optimal attack routes
  - Weighted path analysis based on security risks
  - Cost-based network traversal

### Algorithm Implementation

#### Breadth-First Search (BFS)
- **Use Case**: Network exploration and reachability analysis
- **Complexity**: O(V + E) where V = vertices, E = edges
- **Output**: All nodes reachable from starting point

#### Depth-First Search (DFS)
- **Use Case**: Path finding and attack route discovery
- **Complexity**: O(V + E)
- **Output**: Specific path between two nodes with backtracking

#### Dijkstra's Algorithm
- **Use Case**: Shortest attack path calculation with weighted costs
- **Complexity**: O((V + E) log V) with priority queue
- **Weight System**:
  - Suspicious nodes: Cost 10.0 (highest risk)
  - SSH/TELNET connections: Cost 3.0 (remote access risk)
  - HTTP/HTTPS connections: Cost 1.0 (lower risk)
  - Other protocols: Cost 2.0 (medium risk)

## Project Structure

```
windsurf-project/
├── include/
│   └── NetworkGraph.h          # Graph class declarations
├── src/
│   ├── main.cpp                # Interactive interface and main logic
│   └── NetworkGraph.cpp        # Graph algorithm implementations
├── bin/                        # Compiled executable (created by make)
├── obj/                        # Object files (created by make)
├── Makefile                    # Build configuration
└── README.md                   # This file
```

## Security Applications

### Threat Assessment
- Identify potential attack paths to critical assets
- Calculate risk scores for different network routes
- Prioritize security measures based on attack path analysis

### Network Monitoring
- Real-time visualization of network security status
- Immediate identification of compromised nodes
- Attack chain analysis and reconstruction

### Security Planning
- Test network resilience against various attack scenarios
- Plan security improvements based on path analysis
- Evaluate the effectiveness of security measures

## Example Workflow

1. **Build Your Network**: Add nodes representing servers, clients, and infrastructure
2. **Mark Suspicious Activity**: Flag compromised or high-risk nodes
3. **Set Attack Scenarios**: Choose starting points and critical targets
4. **Run Simulations**: Execute different algorithms to analyze attack paths
5. **Review Results**: Interpret color-coded visualizations to identify risks
6. **Apply Security Measures**: Use insights to strengthen network defenses

## Contributing


This project was developed by Group TTP as part of network security research focusing on graph-based intrusion detection systems.

## License

This project is for educational and research purposes. Please use responsibly and in accordance with applicable laws and regulations.

---

**For technical support or questions, please contact the development team.**
