#include "PlotResults.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

// panel layout constants (3 panels side by side in one SVG)
static const int PANEL_W = 450;
static const int PANEL_H = 420;
static const int PAD_L = 72;
static const int PAD_R = 24;
static const int PAD_T = 48;
static const int PAD_B = 68;
static const int PLOT_W = PANEL_W - PAD_L - PAD_R;
static const int PLOT_H = PANEL_H - PAD_T - PAD_B;

struct ScalRow {
    string family;
    int n;
    string algorithm;
    double avgTime;
    double stdTime;
    double avgSlots;
    double stdSlots;
    double theoOps;
};

struct ValRow {
    string family;
    int n;
    double greedy;
    double wp;
    double exact;
};

struct LegendItem {
    string label;
    string color;
    bool dashed;
    int shape; // 0 = circle, 1 = square, 2 = triangle, -1 = line only
};

// split one CSV line by commas and strip Windows '\r' if present
static vector<string> splitCSV(const string& line) {
    vector<string> cols;
    stringstream ss(line);
    string cell;
    while (getline(ss, cell, ',')) {
        if (!cell.empty() && cell.back() == '\r') cell.pop_back();
        cols.push_back(cell);
    }
    return cols;
}

static bool loadScalabilityCSV(const string& path, vector<ScalRow>& rows) {
    ifstream in(path);
    if (!in.is_open()) return false;

    string line;
    getline(in, line); // skip header
    while (getline(in, line)) {
        if (line.empty() || line == "\r") continue;
        vector<string> c = splitCSV(line);
        if (c.size() < 13) continue;
        try {
            ScalRow r;
            r.family = c[0];
            r.n = stoi(c[1]);
            r.algorithm = c[3];
            r.avgTime = stod(c[4]);
            r.stdTime = stod(c[5]);
            r.avgSlots = stod(c[8]);
            r.stdSlots = stod(c[9]);
            r.theoOps = stod(c[12]);
            rows.push_back(r);
        } catch (...) {
            continue;
        }
    }
    return !rows.empty();
}

static bool loadValidationCSV(const string& path, vector<ValRow>& rows) {
    ifstream in(path);
    if (!in.is_open()) return false;

    string line;
    getline(in, line); // skip header
    while (getline(in, line)) {
        if (line.empty() || line == "\r") continue;
        vector<string> c = splitCSV(line);
        if (c.size() < 6) continue;
        try {
            ValRow r;
            r.family = c[0];
            r.n = stoi(c[1]);
            r.greedy = stod(c[3]);
            r.wp = stod(c[4]);
            r.exact = stod(c[5]);
            rows.push_back(r);
        } catch (...) {
            continue;
        }
    }
    return !rows.empty();
}

// map data values to SVG pixel positions inside panel i
static double toX(double val, int panelIdx, double xMin, double xMax) {
    return panelIdx * PANEL_W + PAD_L + ((val - xMin) / (xMax - xMin)) * PLOT_W;
}

static double toY(double val, double yMax) {
    return PAD_T + PLOT_H - (val / yMax) * PLOT_H;
}

// pick sensible decimal places for Y axis labels based on scale
static string formatYTick(double v, double yMax) {
    if (fabs(v) < 1e-12) return "0";
    ostringstream oss;
    if (yMax < 0.005) oss << fixed << setprecision(5) << v;
    else if (yMax < 0.05) oss << fixed << setprecision(4) << v;
    else if (yMax < 1.0) oss << fixed << setprecision(3) << v;
    else if (yMax < 10.0) oss << fixed << setprecision(2) << v;
    else if (yMax < 100.0) oss << fixed << setprecision(1) << v;
    else oss << fixed << setprecision(0) << v;
    return oss.str();
}

static void drawMarker(ofstream& out, double x, double y, int shape, const string& color) {
    if (shape == 0) {
        out << "<circle cx=\"" << x << "\" cy=\"" << y << "\" r=\"4\" fill=\"" << color << "\"/>\n";
    } else if (shape == 1) {
        out << "<rect x=\"" << (x - 3.5) << "\" y=\"" << (y - 3.5)
            << "\" width=\"7\" height=\"7\" fill=\"" << color << "\"/>\n";
    } else if (shape == 2) {
        out << "<polygon points=\"" << x << "," << (y - 4.5) << " "
            << (x - 4.5) << "," << (y + 3.5) << " "
            << (x + 4.5) << "," << (y + 3.5)
            << "\" fill=\"" << color << "\"/>\n";
    }
}

static void drawPanelFrame(ofstream& out, int panelIdx,
                           const string& title, const string& xLabel, const string& yLabel,
                           double xMin, double xMax, double yMax,
                           const vector<double>& xTicks) {
    double ox = panelIdx * PANEL_W;
    double x0 = ox + PAD_L;
    double x1 = x0 + PLOT_W;
    double y0 = PAD_T;
    double y1 = y0 + PLOT_H;

    out << fixed << setprecision(1);

    // horizontal gridlines + Y ticks (5 intervals)
    for (int t = 0; t <= 5; t++) {
        double v = yMax * t / 5.0;
        double py = toY(v, yMax);
        out << "<line x1=\"" << x0 << "\" y1=\"" << py << "\" x2=\"" << x1 << "\" y2=\"" << py
            << "\" stroke=\"#e6e6e6\" stroke-width=\"1\"/>\n";
        out << "<line x1=\"" << (x0 - 5) << "\" y1=\"" << py << "\" x2=\"" << x0 << "\" y2=\"" << py
            << "\" stroke=\"#333333\" stroke-width=\"1\"/>\n";
        out << "<text x=\"" << (x0 - 8) << "\" y=\"" << (py + 4)
            << "\" text-anchor=\"end\" font-size=\"11\" fill=\"#333333\">"
            << formatYTick(v, yMax) << "</text>\n";
    }

    // vertical gridlines + X ticks
    for (size_t k = 0; k < xTicks.size(); k++) {
        double px = toX(xTicks[k], panelIdx, xMin, xMax);
        out << "<line x1=\"" << px << "\" y1=\"" << y0 << "\" x2=\"" << px << "\" y2=\"" << y1
            << "\" stroke=\"#e6e6e6\" stroke-width=\"1\"/>\n";
        out << "<line x1=\"" << px << "\" y1=\"" << y1 << "\" x2=\"" << px << "\" y2=\"" << (y1 + 5)
            << "\" stroke=\"#333333\" stroke-width=\"1\"/>\n";
        out << "<text x=\"" << px << "\" y=\"" << (y1 + 19)
            << "\" text-anchor=\"middle\" font-size=\"11\" fill=\"#333333\">"
            << (int)round(xTicks[k]) << "</text>\n";
    }

    // plot border box
    out << "<rect x=\"" << x0 << "\" y=\"" << y0 << "\" width=\"" << PLOT_W << "\" height=\"" << PLOT_H
        << "\" fill=\"none\" stroke=\"#333333\" stroke-width=\"1.2\"/>\n";

    // title and axis labels
    double cx = x0 + PLOT_W / 2.0;
    double cy = y0 + PLOT_H / 2.0;
    out << "<text x=\"" << cx << "\" y=\"28\" text-anchor=\"middle\" font-size=\"14\" font-weight=\"bold\" fill=\"#111111\">"
        << title << "</text>\n";
    out << "<text x=\"" << cx << "\" y=\"" << (PANEL_H - 18) << "\" text-anchor=\"middle\" font-size=\"12\" fill=\"#222222\">"
        << xLabel << "</text>\n";
    out << "<text x=\"" << (ox + 18) << "\" y=\"" << cy
        << "\" text-anchor=\"middle\" font-size=\"12\" fill=\"#222222\" transform=\"rotate(-90 "
        << (ox + 18) << " " << cy << ")\">" << yLabel << "</text>\n";
}

static void drawSeries(ofstream& out, int panelIdx,
                       const vector<double>& xs, const vector<double>& ys,
                       const vector<double>& errs,
                       double xMin, double xMax, double yMax,
                       const string& color, bool dashed, int shape) {
    if (xs.empty()) return;

    // error bars (drawn behind line and marker)
    if (!errs.empty()) {
        for (size_t k = 0; k < xs.size(); k++) {
            if (errs[k] <= 0.0) continue;
            double px = toX(xs[k], panelIdx, xMin, xMax);
            double pyTop = toY(ys[k] + errs[k], yMax);
            double pyBot = toY(max(0.0, ys[k] - errs[k]), yMax);
            out << "<line x1=\"" << px << "\" y1=\"" << pyTop << "\" x2=\"" << px << "\" y2=\"" << pyBot
                << "\" stroke=\"" << color << "\" stroke-width=\"1.2\" opacity=\"0.8\"/>\n";
            out << "<line x1=\"" << (px - 4) << "\" y1=\"" << pyTop << "\" x2=\"" << (px + 4) << "\" y2=\"" << pyTop
                << "\" stroke=\"" << color << "\" stroke-width=\"1.2\" opacity=\"0.8\"/>\n";
            out << "<line x1=\"" << (px - 4) << "\" y1=\"" << pyBot << "\" x2=\"" << (px + 4) << "\" y2=\"" << pyBot
                << "\" stroke=\"" << color << "\" stroke-width=\"1.2\" opacity=\"0.8\"/>\n";
        }
    }

    // connecting line
    out << "<polyline fill=\"none\" stroke=\"" << color << "\" stroke-width=\"2\"";
    if (dashed) out << " stroke-dasharray=\"6,4\"";
    out << " points=\"";
    for (size_t k = 0; k < xs.size(); k++) {
        if (k > 0) out << " ";
        out << toX(xs[k], panelIdx, xMin, xMax) << "," << toY(ys[k], yMax);
    }
    out << "\"/>\n";

    // point markers
    if (shape >= 0) {
        for (size_t k = 0; k < xs.size(); k++) {
            drawMarker(out, toX(xs[k], panelIdx, xMin, xMax), toY(ys[k], yMax), shape, color);
        }
    }
}

static void drawLegend(ofstream& out, int panelIdx, const vector<LegendItem>& items, double boxW) {
    double lx = panelIdx * PANEL_W + PAD_L + 10;
    double ly = PAD_T + 8;
    double boxH = items.size() * 19.0 + 10.0;

    out << "<rect x=\"" << lx << "\" y=\"" << ly << "\" width=\"" << boxW << "\" height=\"" << boxH
        << "\" fill=\"#ffffff\" fill-opacity=\"0.9\" stroke=\"#cccccc\" stroke-width=\"1\" rx=\"3\"/>\n";

    for (size_t k = 0; k < items.size(); k++) {
        double yMid = ly + 14.0 + k * 19.0;
        out << "<line x1=\"" << (lx + 8) << "\" y1=\"" << yMid << "\" x2=\"" << (lx + 30) << "\" y2=\"" << yMid
            << "\" stroke=\"" << items[k].color << "\" stroke-width=\"2\"";
        if (items[k].dashed) out << " stroke-dasharray=\"5,3\"";
        out << "/>\n";
        if (items[k].shape >= 0) {
            drawMarker(out, lx + 19.0, yMid, items[k].shape, items[k].color);
        }
        out << "<text x=\"" << (lx + 36) << "\" y=\"" << (yMid + 4)
            << "\" font-size=\"11\" fill=\"#222222\">" << items[k].label << "</text>\n";
    }
}

static void writeSVGHeader(ofstream& out) {
    int totalW = PANEL_W * 3;
    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << totalW
        << "\" height=\"" << PANEL_H << "\" viewBox=\"0 0 " << totalW << " " << PANEL_H
        << "\" font-family=\"Arial, sans-serif\">\n";
    out << "<rect width=\"100%\" height=\"100%\" fill=\"#ffffff\"/>\n";
}

static bool saveRuntimePlot(const vector<ScalRow>& allRows, const vector<string>& families) {
    ofstream out("results/runtime_vs_size.svg");
    if (!out.is_open()) return false;
    writeSVGHeader(out);

    vector<LegendItem> legend = {
        {"Basic Greedy", "#1f77b4", false, 0},
        {"Welsh-Powell", "#ff7f0e", false, 1},
        {"Scaled O(V log V + E)", "#666666", true, -1}
    };

    for (int f = 0; f < 3; f++) {
        vector<double> gx, gy, ge, wx, wy, we, tx, ty, emptyErr;
        double maxN = 100.0;
        double maxY = 0.0;
        double lastTheo = 0.0, lastWpTime = 0.0;

        for (size_t i = 0; i < allRows.size(); i++) {
            if (allRows[i].family != families[f]) continue;
            if (allRows[i].n > maxN) maxN = allRows[i].n;

            if (allRows[i].algorithm == "BasicGreedy") {
                gx.push_back(allRows[i].n);
                gy.push_back(allRows[i].avgTime);
                ge.push_back(allRows[i].stdTime);
                maxY = max(maxY, allRows[i].avgTime + allRows[i].stdTime);
            } else if (allRows[i].algorithm == "WelshPowell") {
                wx.push_back(allRows[i].n);
                wy.push_back(allRows[i].avgTime);
                we.push_back(allRows[i].stdTime);
                tx.push_back(allRows[i].n);
                ty.push_back(allRows[i].theoOps);
                lastTheo = allRows[i].theoOps;
                lastWpTime = allRows[i].avgTime;
                maxY = max(maxY, allRows[i].avgTime + allRows[i].stdTime);
            }
        }

        // scale theoretical curve to match the last Welsh-Powell runtime point
        if (lastTheo > 0.0 && lastWpTime > 0.0) {
            double scale = lastWpTime / lastTheo;
            for (size_t k = 0; k < ty.size(); k++) {
                ty[k] *= scale;
                maxY = max(maxY, ty[k]);
            }
        } else {
            tx.clear();
            ty.clear();
        }

        double niceMaxX = max(100.0, ceil(maxN / 100.0) * 100.0);
        vector<double> xTicks = {0, niceMaxX * 0.25, niceMaxX * 0.5, niceMaxX * 0.75, niceMaxX};
        double xMax = niceMaxX * 1.05;
        if (maxY <= 0.0) maxY = 1.0;
        maxY *= 1.15;

        drawPanelFrame(out, f, families[f] + " Graph", "Number of Courses (V)",
                       "Average Runtime (ms)", 0.0, xMax, maxY, xTicks);
        drawSeries(out, f, gx, gy, ge, 0.0, xMax, maxY, "#1f77b4", false, 0);
        drawSeries(out, f, wx, wy, we, 0.0, xMax, maxY, "#ff7f0e", false, 1);
        drawSeries(out, f, tx, ty, emptyErr, 0.0, xMax, maxY, "#666666", true, -1);
        drawLegend(out, f, legend, 178.0);
    }

    out << "</svg>\n";
    out.close();
    return true;
}

static bool saveSlotsPlot(const vector<ScalRow>& allRows, const vector<string>& families) {
    ofstream out("results/slots_vs_size.svg");
    if (!out.is_open()) return false;
    writeSVGHeader(out);

    vector<LegendItem> legend = {
        {"Basic Greedy", "#1f77b4", false, 0},
        {"Welsh-Powell", "#ff7f0e", false, 1}
    };

    for (int f = 0; f < 3; f++) {
        vector<double> gx, gy, ge, wx, wy, we;
        double maxN = 100.0;
        double maxY = 0.0;

        for (size_t i = 0; i < allRows.size(); i++) {
            if (allRows[i].family != families[f]) continue;
            if (allRows[i].n > maxN) maxN = allRows[i].n;

            if (allRows[i].algorithm == "BasicGreedy") {
                gx.push_back(allRows[i].n);
                gy.push_back(allRows[i].avgSlots);
                ge.push_back(allRows[i].stdSlots);
                maxY = max(maxY, allRows[i].avgSlots + allRows[i].stdSlots);
            } else if (allRows[i].algorithm == "WelshPowell") {
                wx.push_back(allRows[i].n);
                wy.push_back(allRows[i].avgSlots);
                we.push_back(allRows[i].stdSlots);
                maxY = max(maxY, allRows[i].avgSlots + allRows[i].stdSlots);
            }
        }

        double niceMaxX = max(100.0, ceil(maxN / 100.0) * 100.0);
        vector<double> xTicks = {0, niceMaxX * 0.25, niceMaxX * 0.5, niceMaxX * 0.75, niceMaxX};
        double xMax = niceMaxX * 1.05;
        if (maxY <= 0.0) maxY = 1.0;
        maxY *= 1.15;

        drawPanelFrame(out, f, families[f] + " Graph", "Number of Courses (V)",
                       "Exam Slots Used (count)", 0.0, xMax, maxY, xTicks);
        drawSeries(out, f, gx, gy, ge, 0.0, xMax, maxY, "#1f77b4", false, 0);
        drawSeries(out, f, wx, wy, we, 0.0, xMax, maxY, "#ff7f0e", false, 1);
        drawLegend(out, f, legend, 128.0);
    }

    out << "</svg>\n";
    out.close();
    return true;
}

static bool saveValidationPlot(const vector<ValRow>& allRows, const vector<string>& families) {
    ofstream out("results/optimality_validation.svg");
    if (!out.is_open()) return false;
    writeSVGHeader(out);

    vector<LegendItem> legend = {
        {"Basic Greedy", "#1f77b4", false, 0},
        {"Welsh-Powell", "#ff7f0e", false, 1},
        {"Exact Backtracking", "#2ca02c", true, 2}
    };

    for (int f = 0; f < 3; f++) {
        vector<double> xs, gy, wy, ey, emptyErr;
        double minN = 1e9, maxN = 0.0, maxY = 0.0;

        for (size_t i = 0; i < allRows.size(); i++) {
            if (allRows[i].family != families[f]) continue;
            xs.push_back(allRows[i].n);
            gy.push_back(allRows[i].greedy);
            wy.push_back(allRows[i].wp);
            ey.push_back(allRows[i].exact);
            minN = min(minN, (double)allRows[i].n);
            maxN = max(maxN, (double)allRows[i].n);
            maxY = max(maxY, max(allRows[i].greedy, max(allRows[i].wp, allRows[i].exact)));
        }

        if (xs.empty()) {
            minN = 4.0;
            maxN = 10.0;
        }
        double xMin = minN - 0.5;
        double xMax = maxN + 0.5;
        if (maxY <= 0.0) maxY = 1.0;
        maxY *= 1.15;

        drawPanelFrame(out, f, families[f] + " (Small n)", "Number of Courses (V)",
                       "Average Exam Slots Used", xMin, xMax, maxY, xs);
        drawSeries(out, f, xs, gy, emptyErr, xMin, xMax, maxY, "#1f77b4", false, 0);
        drawSeries(out, f, xs, wy, emptyErr, xMin, xMax, maxY, "#ff7f0e", false, 1);
        drawSeries(out, f, xs, ey, emptyErr, xMin, xMax, maxY, "#2ca02c", true, 2);
        drawLegend(out, f, legend, 152.0);
    }

    out << "</svg>\n";
    out.close();
    return true;
}

void generatePlots() {
    vector<ScalRow> scalRows;
    vector<ValRow> valRows;

    bool hasScal = loadScalabilityCSV("results/scalability_results.csv", scalRows);
    bool hasVal = loadValidationCSV("results/validation_results.csv", valRows);

    if (!hasScal || !hasVal) {
        cout << "\n[Warning] CSV files not found in results/. Run Option 5 first.\n";
        return;
    }

    vector<string> families = {"Random", "Structured", "WorstCase"};

    bool ok1 = saveRuntimePlot(scalRows, families);
    bool ok2 = saveSlotsPlot(scalRows, families);
    bool ok3 = saveValidationPlot(valRows, families);

    if (ok1 && ok2 && ok3) {
        cout << "\nPlots saved inside results/:\n";
        cout << "  - results/runtime_vs_size.svg\n";
        cout << "  - results/slots_vs_size.svg\n";
        cout << "  - results/optimality_validation.svg\n";
        cout << "(Double-click any .svg file to open it in your browser.)\n";
    } else {
        cout << "\n[Error] Failed to write one or more SVG files inside results/.\n";
    }
}
