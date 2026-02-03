# INTRAVA - Network Intrusion Visualizer

**Group TTP**  
*Members: M.Mohsin, Hassan Ali, and Malik Shahzaib*

## Overview

INTRAVA is a modern Qt-based network intrusion detection and visualization tool built in C++ that helps security professionals analyze network topologies, identify potential attack paths, and assess security vulnerabilities through advanced graph algorithms and interactive graphical visualization with real-time animations.

## Features

- **Modern Qt GUI**: Sleek, resizable interface with neomorphic styling and dark theme
- **Interactive Network Building**: Dynamically add nodes and connections through intuitive dialogs
- **Real-time Graphical Visualization**: Color-coded network graph with circular layout
- **Animated Algorithm Demonstrations**: Step-by-step visual animations for BFS, DFS, and Dijkstra algorithms
- **Multiple Pathfinding Algorithms**: BFS exploration, DFS path finding, and Dijkstra's shortest attack path with cost display
- **Security Assessment**: Automatic threat detection and risk evaluation with visual feedback
- **Comprehensive Output Panel**: Detailed step-by-step algorithm execution logs

## Installation & Compilation

### Prerequisites

- Qt6 development libraries
- C++17 compatible compiler (g++, clang++)
- qmake (included with Qt)
- Make utility

### Compilation

1. Clone or download the project files
2. Navigate to the project directory
3. Compile using qmake and make:

```bash
# Generate Makefile with qmake
qmake intrava.pro

# Compile the project
make

# For release build (default)
make release

# Clean build artifacts
make clean
```

The executable will be created in the `release/` directory as `intrava.exe`.

### Deployment

For distribution, use Qt's deployment tool:

```bash
# Deploy Qt dependencies
windeployqt release/intrava.exe
```

## Usage

### Running the Application

```bash
# Run the executable
./release/intrava.exe
```

### GUI Interface

The application features a modern, resizable window with:

- **Graphics View**: Central area displaying the network graph
- **Output Panel**: Bottom text area showing algorithm execution details
- **Button Grid**: Control panel with the following functions:

#### Network Management
- **Add Node**: Create new network nodes with IP, hostname, port, and security status
- **Add Connection**: Establish connections between nodes with protocol and data transfer info

#### Algorithm Controls
- **Set Start Point**: Select the origin point for attack simulations
- **Set Target**: Choose the destination for pathfinding algorithms
- **Run BFS**: Animate breadth-first exploration from start node
- **Run DFS**: Animate depth-first path finding to target
- **Run Dijkstra**: Animate shortest path calculation with cost display

#### Information Display
- **Display Status**: Show complete network topology details
- **Display Summary**: Overall security assessment
- **Clear Graph**: Reset the network graph

## Visual Elements

### Node Representation
- **Green Circles**: Secure network nodes
- **Red Circles**: Compromised or suspicious nodes
- **Blue Highlight**: Current node during algorithm animation
- **Text Labels**: IP address and hostname below each node

### Edge Representation
- **Black Lines**: Normal network connections
- **Blue Lines**: Highlighted connections during algorithm animation

### Animation Features
- **Step-by-Step Progression**: 1-second intervals between animation steps
- **Color Transitions**: Nodes and edges change color to show algorithm progress
- **Cost Display**: Dijkstra algorithm shows cumulative costs in output panel
- **Path Highlighting**: Final paths remain highlighted after animation completion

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
- **Visualization**: Animates node discovery level by level from start point

#### Depth-First Search (DFS)
- **Use Case**: Path finding and attack route discovery
- **Complexity**: O(V + E)
- **Visualization**: Animates the path from start to target with backtracking

#### Dijkstra's Algorithm
- **Use Case**: Shortest attack path calculation with weighted costs
- **Complexity**: O((V + E) log V) with priority queue
- **Weight System**:
  - Suspicious nodes: Cost 10.0 (highest risk)
  - SSH/TELNET connections: Cost 3.0 (remote access risk)
  - HTTP/HTTPS connections: Cost 1.0 (lower risk)
  - Other protocols: Cost 2.0 (medium risk)
- **Visualization**: Shows step-by-step path construction with cost accumulation

## Project Structure

```
windsurf-project/
├── include/
│   ├── MainWindow.h            # Qt GUI class declarations
│   └── NetworkGraph.h          # Graph class declarations
├── src/
│   ├── main.cpp                # Qt application entry point
│   ├── MainWindow.cpp          # GUI implementation and logic
│   └── NetworkGraph.cpp        # Graph algorithm implementations
├── release/                    # Compiled executable and Qt libraries
├── obj/                        # Object files (created by make)
├── intrava.pro                 # Qt project configuration
├── style.qss                   # Qt stylesheet for neomorphic theme
├── Makefile                    # Build configuration (generated by qmake)
├── .gitignore                  # Git ignore rules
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

1. **Build Your Network**: Use "Add Node" and "Add Connection" to model your infrastructure
2. **Mark Security Status**: Flag compromised nodes during creation
3. **Set Attack Scenarios**: Choose starting points and critical targets
4. **Run Visual Simulations**: Execute algorithms and watch animated path discovery
5. **Analyze Results**: Review color-coded visualizations and cost metrics
6. **Apply Security Measures**: Use insights to strengthen network defenses

## Contributing

This project was developed by Group TTP as part of network security research focusing on graph-based intrusion detection systems with modern GUI visualization.

## License

This project is for educational and research purposes. Please use responsibly and in accordance with applicable laws and regulations.

---

**For technical support or questions, please contact the development team.**
