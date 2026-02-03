#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QComboBox>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTimer>
#include "NetworkGraph.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void addNode();
    void addConnection();
    void setStartPoint();
    void setTarget();
    void runBFS();
    void runDFS();
    void runDijkstra();
    void displayStatus();
    void displaySummary();
    void clearGraph();
    void animateStep();

private:
    NetworkGraph graph;
    std::string start_ip;
    std::string target_ip;

    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QTextEdit *outputText;
    QGridLayout *buttonLayout;
    QGraphicsScene *scene;
    QGraphicsView *graphicsView;

    QTimer *animationTimer;
    int animationStep;
    std::vector<std::tuple<int, int, double>> animationSteps; // node_id, prev_id, cost
    std::vector<QGraphicsEllipseItem*> nodeItems;
    std::vector<QGraphicsLineItem*> edgeItems;

    QPushButton *addNodeBtn;
    QPushButton *addConnBtn;
    QPushButton *setStartBtn;
    QPushButton *setTargetBtn;
    QPushButton *bfsBtn;
    QPushButton *dfsBtn;
    QPushButton *dijkstraBtn;
    QPushButton *statusBtn;
    QPushButton *summaryBtn;
    QPushButton *clearBtn;

    // Dialogs for inputs
    void showAddNodeDialog();
    void showAddConnectionDialog();
    void showSetStartDialog();
    void showSetTargetDialog();

    void drawGraph();
    void animatePath(const std::vector<std::string>& path, const QString& color);
    void resetColors();
};

#endif // MAINWINDOW_H