#include "MainWindow.h"
#include <QApplication>
#include <QInputDialog>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QFile>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QTimer>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <sstream>
#include <tuple>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), graph() {
    setWindowTitle("Intrava - Network Intrusion Visualizer");
    setMinimumSize(1000, 700);
    resize(1200, 800);

    // Load neomorphic style
    QFile file("style.qss");
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(file.readAll());
        setStyleSheet(styleSheet);
    }

    centralWidget = new QWidget;
    setCentralWidget(centralWidget);

    mainLayout = new QVBoxLayout(centralWidget);

    // Graphics view for network visualization
    scene = new QGraphicsScene(this);
    graphicsView = new QGraphicsView(scene);
    graphicsView->setRenderHint(QPainter::Antialiasing);
    graphicsView->setBackgroundBrush(QColor(240, 248, 255));
    mainLayout->addWidget(graphicsView);

    // Animation timer
    animationTimer = new QTimer(this);
    connect(animationTimer, &QTimer::timeout, this, &MainWindow::animateStep);

    outputText = new QTextEdit;
    outputText->setReadOnly(true);
    outputText->setMaximumHeight(200);
    mainLayout->addWidget(outputText);

    buttonLayout = new QGridLayout;
    mainLayout->addLayout(buttonLayout);

    addNodeBtn = new QPushButton("Add Node");
    addConnBtn = new QPushButton("Add Connection");
    setStartBtn = new QPushButton("Set Start Point");
    setTargetBtn = new QPushButton("Set Target");
    bfsBtn = new QPushButton("Run BFS");
    dfsBtn = new QPushButton("Run DFS");
    dijkstraBtn = new QPushButton("Run Dijkstra");
    statusBtn = new QPushButton("Display Status");
    summaryBtn = new QPushButton("Display Summary");
    clearBtn = new QPushButton("Clear Graph");

    buttonLayout->addWidget(addNodeBtn, 0, 0);
    buttonLayout->addWidget(addConnBtn, 0, 1);
    buttonLayout->addWidget(setStartBtn, 0, 2);
    buttonLayout->addWidget(setTargetBtn, 0, 3);
    buttonLayout->addWidget(bfsBtn, 1, 0);
    buttonLayout->addWidget(dfsBtn, 1, 1);
    buttonLayout->addWidget(dijkstraBtn, 1, 2);
    buttonLayout->addWidget(statusBtn, 1, 3);
    buttonLayout->addWidget(summaryBtn, 2, 0);
    buttonLayout->addWidget(clearBtn, 2, 1);

    connect(addNodeBtn, &QPushButton::clicked, this, &MainWindow::addNode);
    connect(addConnBtn, &QPushButton::clicked, this, &MainWindow::addConnection);
    connect(setStartBtn, &QPushButton::clicked, this, &MainWindow::setStartPoint);
    connect(setTargetBtn, &QPushButton::clicked, this, &MainWindow::setTarget);
    connect(bfsBtn, &QPushButton::clicked, this, &MainWindow::runBFS);
    connect(dfsBtn, &QPushButton::clicked, this, &MainWindow::runDFS);
    connect(dijkstraBtn, &QPushButton::clicked, this, &MainWindow::runDijkstra);
    connect(statusBtn, &QPushButton::clicked, this, &MainWindow::displayStatus);
    connect(summaryBtn, &QPushButton::clicked, this, &MainWindow::displaySummary);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearGraph);

    // Load sample network
    outputText->append("Starting Intrava - Network Intrusion Visualizer\n");
    outputText->append("Loading sample network...\n");
    graph.add_node("192.168.1.100", "web-server", 80, false);
    graph.add_node("192.168.1.101", "db-server", 3306, false);
    graph.add_node("192.168.1.50", "client-1", 0, false);
    graph.add_node("10.0.0.254", "unknown-host", 22, true);
    graph.add_edge(0, 1, "MySQL", 512, 0.0);
    graph.add_edge(2, 0, "HTTP", 1024, 0.0);
    graph.add_edge(3, 0, "SSH", 256, 0.0);
    outputText->append("Sample network loaded!\n");

    drawGraph();
}

MainWindow::~MainWindow() {}

void MainWindow::addNode() {
    QDialog dialog(this);
    dialog.setWindowTitle("Add Network Node");

    QFormLayout form(&dialog);
    QLineEdit *ipEdit = new QLineEdit;
    QLineEdit *hostEdit = new QLineEdit;
    QLineEdit *portEdit = new QLineEdit;
    QComboBox *suspiciousBox = new QComboBox;
    suspiciousBox->addItem("No", "false");
    suspiciousBox->addItem("Yes", "true");

    form.addRow("IP Address:", ipEdit);
    form.addRow("Hostname:", hostEdit);
    form.addRow("Port:", portEdit);
    form.addRow("Suspicious:", suspiciousBox);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        std::string ip = ipEdit->text().toStdString();
        std::string host = hostEdit->text().toStdString();
        int port = portEdit->text().toInt();
        bool suspicious = suspiciousBox->currentData().toBool();
        graph.add_node(ip, host, port, suspicious);
        outputText->append(QString("Added node: %1 (%2:%3) %4\n").arg(ip.c_str()).arg(host.c_str()).arg(port).arg(suspicious ? "[SUSPICIOUS]" : ""));
    }
}

void MainWindow::addConnection() {
    QDialog dialog(this);
    dialog.setWindowTitle("Add Connection");

    QFormLayout form(&dialog);
    QLineEdit *srcEdit = new QLineEdit;
    QLineEdit *destEdit = new QLineEdit;
    QLineEdit *protoEdit = new QLineEdit;
    QLineEdit *bytesEdit = new QLineEdit;

    form.addRow("Source IP:", srcEdit);
    form.addRow("Destination IP:", destEdit);
    form.addRow("Protocol:", protoEdit);
    form.addRow("Bytes:", bytesEdit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        std::string src = srcEdit->text().toStdString();
        std::string dest = destEdit->text().toStdString();
        std::string proto = protoEdit->text().toStdString();
        int bytes = bytesEdit->text().toInt();
        int src_id = graph.find_node_by_ip(src);
        int dest_id = graph.find_node_by_ip(dest);
        if (src_id != -1 && dest_id != -1) {
            graph.add_edge(src_id, dest_id, proto, bytes, 0.0);
            outputText->append(QString("Added connection: %1 -> %2 [%3, %4 bytes]\n").arg(src.c_str()).arg(dest.c_str()).arg(proto.c_str()).arg(bytes));
        } else {
            QMessageBox::warning(this, "Error", "Invalid IP addresses!");
        }
    }
}

void MainWindow::setStartPoint() {
    QStringList nodes;
    for (const auto& node : graph.get_nodes()) {
        nodes << QString("%1 (%2)").arg(node.ip_address.c_str()).arg(node.hostname.c_str());
    }
    bool ok;
    QString item = QInputDialog::getItem(this, "Set Intrusion Starting Point", "Select node:", nodes, 0, false, &ok);
    if (ok && !item.isEmpty()) {
        int index = nodes.indexOf(item);
        start_ip = graph.get_nodes()[index].ip_address;
        outputText->append(QString("Starting point set to: %1\n").arg(start_ip.c_str()));
    }
}

void MainWindow::setTarget() {
    QStringList nodes;
    for (const auto& node : graph.get_nodes()) {
        nodes << QString("%1 (%2)").arg(node.ip_address.c_str()).arg(node.hostname.c_str());
    }
    bool ok;
    QString item = QInputDialog::getItem(this, "Set Critical Asset Target", "Select node:", nodes, 0, false, &ok);
    if (ok && !item.isEmpty()) {
        int index = nodes.indexOf(item);
        target_ip = graph.get_nodes()[index].ip_address;
        outputText->append(QString("Target set to: %1\n").arg(target_ip.c_str()));
    }
}

void MainWindow::runBFS() {
    if (start_ip.empty()) {
        QMessageBox::warning(this, "Error", "Please set a starting point first!");
        return;
    }
    outputText->append("Running BFS Exploration...\n");
    std::vector<std::string> visited_order = graph.bfs_explore(start_ip);
    if (!visited_order.empty()) {
        resetColors();
        // Prepare animation steps
        animationSteps.clear();
        animationStep = 0;
        int prevId = -1;
        for (const auto& ip : visited_order) {
            int id = graph.find_node_by_ip(ip);
            animationSteps.emplace_back(id, prevId, 0.0);
            prevId = id;
        }
        animationTimer->start(1000);
        outputText->append("BFS exploration animating...\n");
    } else {
        outputText->append("No nodes to explore.\n");
    }
}

void MainWindow::runDFS() {
    if (start_ip.empty() || target_ip.empty()) {
        QMessageBox::warning(this, "Error", "Please set starting point and target first!");
        return;
    }
    outputText->append("Running DFS Path Finding...\n");
    std::vector<std::string> path;
    bool found = graph.dfs_search(start_ip, target_ip, path);
    if (found) {
        resetColors();
        // Prepare animation steps
        animationSteps.clear();
        animationStep = 0;
        int prevId = -1;
        for (const auto& ip : path) {
            int id = graph.find_node_by_ip(ip);
            animationSteps.emplace_back(id, prevId, 0.0);
            prevId = id;
        }
        animationTimer->start(1000); // 1 second per step
        outputText->append("DFS path found. Animating...\n");
    } else {
        outputText->append("No path found.\n");
    }
}

void MainWindow::runDijkstra() {
    if (start_ip.empty() || target_ip.empty()) {
        QMessageBox::warning(this, "Error", "Please set starting point and target first!");
        return;
    }
    outputText->append("Running Dijkstra's Shortest Attack Path...\n");
    std::vector<std::string> path;
    double cost;
    bool found = graph.dijkstra_shortest_path(start_ip, target_ip, path, cost);
    if (found) {
        resetColors();
        // Prepare animation steps
        animationSteps.clear();
        animationStep = 0;
        int prevId = -1;
        for (const auto& ip : path) {
            int id = graph.find_node_by_ip(ip);
            animationSteps.emplace_back(id, prevId, cost); // Use total cost for now
            prevId = id;
        }
        animationTimer->start(1000);
        outputText->append(QString("Dijkstra path found with cost %1. Animating...\n").arg(cost));
    } else {
        outputText->append("No path found.\n");
    }
}

void MainWindow::displayStatus() {
    outputText->append("=== NETWORK STATUS VISUALIZATION ===\n");
    const auto& nodes = graph.get_nodes();
    const auto& edges = graph.get_edges();
    outputText->append("Nodes:\n");
    for (size_t i = 0; i < nodes.size(); ++i) {
        const auto& node = nodes[i];
        QString status = node.is_suspicious ? "COMPROMISED" : "SECURE";
        outputText->append(QString("  [%1] %2 (%3:%4) - %5\n").arg(i).arg(node.ip_address.c_str()).arg(node.hostname.c_str()).arg(node.port).arg(status));
    }
    outputText->append("Connections:\n");
    for (size_t i = 0; i < edges.size(); ++i) {
        const auto& edge = edges[i];
        const auto& src_node = nodes[edge.source_node_id];
        const auto& dest_node = nodes[edge.dest_node_id];
        outputText->append(QString("  [%1] %2 -> %3 [%4, %5 bytes]\n").arg(i).arg(src_node.ip_address.c_str()).arg(dest_node.ip_address.c_str()).arg(edge.protocol.c_str()).arg(edge.bytes_transferred));
    }
    outputText->append("=====================================\n");
}

void MainWindow::displaySummary() {
    outputText->append("=== SECURITY SUMMARY ===\n");
    // Placeholder
    outputText->append("Summary displayed.\n");
}

void MainWindow::clearGraph() {
    graph.clear();
    scene->clear();
    outputText->append("Graph cleared.\n");
    drawGraph();
}

void MainWindow::drawGraph() {
    scene->clear();
    nodeItems.clear();
    edgeItems.clear();
    const auto& nodes = graph.get_nodes();
    const auto& edges = graph.get_edges();

    // Position nodes in a circle
    int centerX = 400;
    int centerY = 300;
    int radius = 200;
    std::vector<QPointF> positions;
    for (size_t i = 0; i < nodes.size(); ++i) {
        double angle = 2 * 3.14159 * i / nodes.size();
        int x = centerX + radius * cos(angle);
        int y = centerY + radius * sin(angle);
        positions.push_back(QPointF(x, y));

        QColor color = nodes[i].is_suspicious ? Qt::red : Qt::green;
        QGraphicsEllipseItem *ellipse = scene->addEllipse(x - 25, y - 25, 50, 50, QPen(color), QBrush(color));
        nodeItems.push_back(ellipse);
        QGraphicsTextItem *text = scene->addText(QString("%1\n%2").arg(nodes[i].ip_address.c_str()).arg(nodes[i].hostname.c_str()));
        text->setPos(x - 25, y + 25);
    }

    // Draw edges
    for (const auto& edge : edges) {
        QPointF srcPos = positions[edge.source_node_id];
        QPointF destPos = positions[edge.dest_node_id];
        QGraphicsLineItem *line = scene->addLine(srcPos.x(), srcPos.y(), destPos.x(), destPos.y(), QPen(Qt::black, 2));
        edgeItems.push_back(line);
    }
}

void MainWindow::animatePath(const std::vector<std::string>& path, const QString& color) {
    // Simple animation: highlight nodes in path
    const auto& nodes = graph.get_nodes();
    for (const auto& ip : path) {
        int id = graph.find_node_by_ip(ip);
        if (id != -1) {
            // Find the ellipse and change color temporarily
            // For simplicity, just log
            outputText->append(QString("Highlighting %1\n").arg(ip.c_str()));
        }
    }
}

void MainWindow::resetColors() {
    const auto& nodes = graph.get_nodes();
    for (size_t i = 0; i < nodeItems.size(); ++i) {
        QColor color = nodes[i].is_suspicious ? Qt::red : Qt::green;
        nodeItems[i]->setBrush(QBrush(color));
    }
    for (auto& edgeItem : edgeItems) {
        edgeItem->setPen(QPen(Qt::black, 2));
    }
}

void MainWindow::animateStep() {
    if (animationStep >= animationSteps.size()) {
        animationTimer->stop();
        return;
    }

    auto [nodeId, prevNodeId, cost] = animationSteps[animationStep];
    const auto& nodes = graph.get_nodes();

    // Highlight current node
    if (nodeId < nodeItems.size()) {
        QColor originalColor = nodes[nodeId].is_suspicious ? Qt::red : Qt::green;
        nodeItems[nodeId]->setBrush(QBrush(Qt::blue));
    }

    // Highlight edge if prev exists
    if (prevNodeId != -1) {
        // Find the edge between prev and node
        for (size_t i = 0; i < edgeItems.size(); ++i) {
            const auto& edge = graph.get_edges()[i];
            if ((edge.source_node_id == prevNodeId && edge.dest_node_id == nodeId) ||
                (edge.source_node_id == nodeId && edge.dest_node_id == prevNodeId)) {
                edgeItems[i]->setPen(QPen(Qt::blue, 3));
                break;
            }
        }
    }

    // Update output
    QString costStr = (cost > 0) ? QString(" (cost: %1)").arg(cost) : "";
    outputText->append(QString("Step %1: Visiting node %2%3")
                       .arg(animationStep + 1)
                       .arg(nodes[nodeId].ip_address.c_str())
                       .arg(costStr));

    animationStep++;
}