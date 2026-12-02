#ifndef DAA_SVG_GRAPH_H
#define DAA_SVG_GRAPH_H

#include <cmath>
#include <fstream>
#include <string>
#include <vector>

inline bool writeSvg(const std::string& fileName, const std::string& title,
                     const std::string& yLabel, const std::vector<int>& sizes,
                     const std::vector<std::string>& names,
                     const std::vector<std::vector<double>>& curves, int measuredCurves) {
    if (sizes.size() < 2 || sizes.front() == sizes.back()) {
        return false;
    }
    std::ofstream svg(fileName);
    if (!svg) {
        return false;
    }

    const std::string colors[] = {"#005ca9", "#b33c00", "#087846", "#8c348f", "#555555"};
    const int left = 100, right = 650, top = 65, bottom = 405;
    const int tickCount = 5;
    double largest = 0;
    for (int series = 0; series < static_cast<int>(curves.size()); series++) {
        for (int i = 0; i < static_cast<int>(sizes.size()); i++) {
            if (curves[series][i] > largest) {
                largest = curves[series][i];
            }
        }
    }

    double step = std::ceil(largest / tickCount);
    if (step == 0) {
        step = 1;
    }
    double yMax = step * tickCount;
    double xScale = static_cast<double>(right - left) / (sizes.back() - sizes.front());
    double yScale = (bottom - top) / yMax;

    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"910\" height=\"490\""
        << " viewBox=\"0 0 910 490\">\n"
        << "<rect width=\"910\" height=\"490\" fill=\"white\"/>\n"
        << "<g font-family=\"sans-serif\" font-size=\"13\" fill=\"#222\">\n"
        << "<text x=\"455\" y=\"32\" text-anchor=\"middle\" font-size=\"22\">"
        << title << "</text>\n";

    for (int tick = 0; tick <= tickCount; tick++) {
        double value = tick * step;
        double y = bottom - value * yScale;
        svg << "<line x1=\"" << left << "\" y1=\"" << y << "\" x2=\"" << right
            << "\" y2=\"" << y << "\" stroke=\"#e2e2e2\"/>\n"
            << "<text x=\"" << left - 9 << "\" y=\"" << y
            << "\" dy=\"0.35em\" text-anchor=\"end\">"
            << static_cast<long long>(value) << "</text>\n";
    }
    // Label a few measured sizes and still plot every point below.
    int last = static_cast<int>(sizes.size()) - 1;
    int xTicks = last < tickCount ? last : tickCount;
    for (int tick = 0; tick <= xTicks; tick++) {
        int i = last * tick / xTicks;
        double x = left + (sizes[i] - sizes.front()) * xScale;
        svg << "<line x1=\"" << x << "\" y1=\"" << top << "\" x2=\"" << x
            << "\" y2=\"" << bottom << "\" stroke=\"#e2e2e2\"/>\n"
            << "<text x=\"" << x << "\" y=\"" << bottom + 23
            << "\" text-anchor=\"middle\">" << sizes[i] << "</text>\n";
    }

    svg << "<path d=\"M " << left << ' ' << top << " V " << bottom << " H " << right
        << "\" fill=\"none\" stroke=\"#222\"/>\n"
        << "<text x=\"" << (left + right) / 2
        << "\" y=\"463\" text-anchor=\"middle\">Input size (n)</text>\n"
        << "<text transform=\"translate(24 " << (top + bottom) / 2
        << ") rotate(-90)\" text-anchor=\"middle\">" << yLabel << "</text>\n";

    for (int series = 0; series < static_cast<int>(curves.size()); series++) {
        std::string dash;
        if (series >= measuredCurves) {
            dash = " stroke-dasharray=\"7 5\"";
        }

        svg << "<polyline fill=\"none\" stroke=\"" << colors[series]
            << "\" stroke-width=\"2\"" << dash << " points=\"";
        for (int i = 0; i < static_cast<int>(sizes.size()); i++) {
            double x = left + (sizes[i] - sizes.front()) * xScale;
            double y = bottom - curves[series][i] * yScale;
            svg << x << ',' << y << ' ';
        }
        svg << "\"/>\n";

        if (series < measuredCurves) {
            for (int i = 0; i < static_cast<int>(sizes.size()); i++) {
                double x = left + (sizes[i] - sizes.front()) * xScale;
                double y = bottom - curves[series][i] * yScale;
                svg << "<circle cx=\"" << x << "\" cy=\"" << y
                    << "\" r=\"3\" fill=\"" << colors[series] << "\"/>\n";
            }
        }

        int legendY = top + 18 + 26 * series;
        svg << "<line x1=\"680\" y1=\"" << legendY << "\" x2=\"710\" y2=\"" << legendY
            << "\" stroke=\"" << colors[series] << "\" stroke-width=\"2\"" << dash << "/>\n"
            << "<text x=\"720\" y=\"" << legendY << "\" dy=\"0.35em\">"
            << names[series] << "</text>\n";
    }

    svg << "</g>\n</svg>\n";
    svg.close();
    return static_cast<bool>(svg);
}

#endif
