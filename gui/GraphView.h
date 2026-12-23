#ifndef GRAPH_VIEW_H
#define GRAPH_VIEW_H

#include <string>
#include <vector>

#include <QColor>
#include <QWidget>

using namespace std;

// One exam in the drawing. slot is its time slot (1, 2, 3, ...), or 0 when not scheduled.
// visitStep is when the greedy algorithm colored it (1 = first), or 0 when unknown.
struct GraphNode {
    string examId;
    string courseCode;
    int slot;
    int visitStep;
};

// One conflict in the drawing: the two exams (positions in the node list) and how many students they share.
struct GraphEdge {
    int first;
    int second;
    int sharedStudents;
};

// Draws the conflict graph: one circle per exam, one line per conflict.
// Each circle is filled with the color of its time slot, so circles with the same color take place
// at the same time, and two circles joined by a line never have the same color.
class GraphView : public QWidget {
public:
    explicit GraphView(QWidget* parent = nullptr);

    void setGraph(const vector<GraphNode>& newNodes, const vector<GraphEdge>& newEdges, const string& newTitle,
                  const string& newVisitingOrder);

    // The fill color used for a time slot (slot 0 = not scheduled = grey).
    static QColor slotColor(int slot);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    vector<GraphNode> nodes;
    vector<GraphEdge> edges;
    string title;
    string visitingOrder;  // e.g. "E1 -> E2 -> E4"
};

#endif
