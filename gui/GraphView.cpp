#include "GraphView.h"

#include <algorithm>
#include <cmath>
#include <map>

#include <QPainter>
#include <QPen>

using namespace std;

GraphView::GraphView(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(600, 450);
}

void GraphView::setGraph(const vector<GraphNode>& newNodes, const vector<GraphEdge>& newEdges,
                         const string& newTitle, const string& newVisitingOrder)
{
    nodes = newNodes;
    edges = newEdges;
    title = newTitle;
    visitingOrder = newVisitingOrder;
    update();  // asks Qt to call paintEvent again
}

QColor GraphView::slotColor(int slot)
{
    if (slot <= 0) {
        return QColor(210, 210, 210);
    }
    static const QColor palette[] = {
        QColor(102, 194, 165), QColor(252, 141, 98),  QColor(141, 160, 203), QColor(231, 138, 195),
        QColor(166, 216, 84),  QColor(255, 217, 47),  QColor(229, 196, 148), QColor(128, 177, 211),
    };
    const int paletteSize = sizeof(palette) / sizeof(palette[0]);
    if (slot <= paletteSize) {
        return palette[slot - 1];
    }
    return QColor::fromHsv((slot * 47) % 360, 120, 235);  // more slots than palette colors
}

void GraphView::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    QFont normalFont = font();
    QFont boldFont = font();
    boldFont.setBold(true);
    QFont smallFont = font();
    smallFont.setPointSize(max(7, smallFont.pointSize() - 1));
    QFont titleFont = boldFont;
    titleFont.setPointSize(titleFont.pointSize() + 2);

    painter.setPen(Qt::black);
    painter.setFont(titleFont);
    painter.drawText(QRectF(12, 8, width() - 24, 30), Qt::AlignLeft | Qt::AlignVCenter, QString::fromStdString(title));

    if (nodes.empty()) {
        painter.setFont(normalFont);
        painter.drawText(rect(), Qt::AlignCenter, "No exams to show.");
        return;
    }

    // ---- Place the exams evenly on a circle (left part of the window; the legend is on the right).
    const double legendWidth = 240;
    const double nodeRadius = 34;
    QRectF area(10, 45, width() - legendWidth - 30, height() - 55);
    QPointF center = area.center();
    double ringRadius = max(0.0, min(area.width(), area.height()) / 2 - nodeRadius - 15);
    const double pi = acos(-1.0);

    vector<QPointF> positions;
    for (size_t i = 0; i < nodes.size(); i++) {
        if (nodes.size() == 1) {
            positions.push_back(center);
            continue;
        }
        double angle = -pi / 2 + 2 * pi * static_cast<double>(i) / static_cast<double>(nodes.size());
        positions.push_back(QPointF(center.x() + ringRadius * cos(angle), center.y() + ringRadius * sin(angle)));
    }

    // ---- Conflicts: a line between the two exams, with the number of shared students in the middle.
    for (const GraphEdge& edge : edges) {
        painter.setPen(QPen(QColor(120, 120, 120), 2));
        painter.drawLine(positions[edge.first], positions[edge.second]);

        QPointF middle = (positions[edge.first] + positions[edge.second]) / 2;
        QRectF badge(middle.x() - 11, middle.y() - 10, 22, 20);
        painter.setPen(QPen(QColor(120, 120, 120), 1));
        painter.setBrush(Qt::white);
        painter.drawEllipse(badge);
        painter.setPen(QColor(50, 50, 50));
        painter.setFont(smallFont);
        painter.drawText(badge, Qt::AlignCenter, QString::number(edge.sharedStudents));
    }

    // ---- Exams: a circle filled with the color of its time slot.
    for (size_t i = 0; i < nodes.size(); i++) {
        QRectF circle(positions[i].x() - nodeRadius, positions[i].y() - nodeRadius, 2 * nodeRadius, 2 * nodeRadius);
        painter.setPen(QPen(Qt::black, 2));
        painter.setBrush(slotColor(nodes[i].slot));
        painter.drawEllipse(circle);

        painter.setPen(Qt::black);
        painter.setFont(boldFont);
        painter.drawText(QRectF(circle.x(), circle.y() + 10, circle.width(), 22), Qt::AlignCenter,
                         QString::fromStdString(nodes[i].examId));
        painter.setFont(smallFont);
        painter.drawText(QRectF(circle.x() - 10, circle.center().y(), circle.width() + 20, 22), Qt::AlignCenter,
                         QString::fromStdString(nodes[i].courseCode));

        // Small dark badge at the top right: the step at which the algorithm colored this exam.
        if (nodes[i].visitStep > 0) {
            QRectF badge(circle.right() - 16, circle.top() - 6, 22, 22);
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(40, 40, 40));
            painter.drawEllipse(badge);
            painter.setPen(Qt::white);
            painter.setFont(boldFont);
            painter.drawText(badge, Qt::AlignCenter, QString::number(nodes[i].visitStep));
        }
    }

    // ---- Legend: which exams are in each time slot.
    map<int, vector<string>> examsPerSlot;
    for (const GraphNode& node : nodes) {
        examsPerSlot[node.slot].push_back(node.examId);
    }

    double x = width() - legendWidth - 10;
    double y = 55;
    painter.setPen(Qt::black);
    painter.setFont(boldFont);
    painter.drawText(QPointF(x, y), "Time slots");
    y += 14;

    painter.setFont(normalFont);
    for (const auto& entry : examsPerSlot) {
        painter.setPen(QPen(Qt::black, 1));
        painter.setBrush(slotColor(entry.first));
        painter.drawRect(QRectF(x, y, 18, 18));

        QString label = entry.first == 0 ? QString("Not scheduled: ") : QString("Slot %1: ").arg(entry.first);
        for (size_t i = 0; i < entry.second.size(); i++) {
            label += QString::fromStdString(entry.second[i]);
            if (i + 1 < entry.second.size()) {
                label += ", ";
            }
        }
        painter.drawText(QRectF(x + 26, y - 2, legendWidth - 26, 22), Qt::AlignLeft | Qt::AlignVCenter, label);
        y += 26;
    }

    if (!visitingOrder.empty()) {
        y += 10;
        painter.setPen(Qt::black);
        painter.setFont(boldFont);
        painter.drawText(QPointF(x, y + 12), "Visiting order");
        y += 20;
        painter.setFont(normalFont);
        QRectF orderBox(x, y, legendWidth, 80);
        QRectF used = painter.boundingRect(orderBox, Qt::TextWordWrap, QString::fromStdString(visitingOrder));
        painter.drawText(orderBox, Qt::TextWordWrap, QString::fromStdString(visitingOrder));
        y += used.height();
    }

    y += 14;
    painter.setFont(smallFont);
    painter.setPen(QColor(70, 70, 70));
    painter.drawText(QRectF(x, y, legendWidth, 140), Qt::TextWordWrap,
                     "Circle = an exam. Dark badge = the step at which greedy coloring visited it. "
                     "Line = the two exams share students (the number is how many). "
                     "Same color = same time slot: joined exams never have the same color.");
}
