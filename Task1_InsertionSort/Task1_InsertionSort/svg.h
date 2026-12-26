// Tiny SVG line-chart writer (no external libraries needed)
#pragma once
#include <algorithm>
#include <fstream>
#include <string>
#include <vector>

struct Series { std::string name, color; std::vector<double> y; };

inline void saveChart(const std::string& file, const std::string& title,
                      const std::vector<int>& x, const std::vector<Series>& s) {
    const double W = 800, H = 500, L = 80, R = 20, T = 50, B = 60;
    double maxY = 1e-9, maxX = x.back();
    for (const auto& a : s)
        for (double v : a.y) maxY = std::max(maxY, v);
    auto px = [&](double v) { return L + v / maxX * (W - L - R); };
    auto py = [&](double v) { return H - B - v / maxY * (H - T - B); };

    std::ofstream f(file);
    f << "<svg xmlns='http://www.w3.org/2000/svg' width='800' height='500' font-family='Arial' font-size='13'>\n"
      << "<rect width='800' height='500' fill='white'/>\n"
      << "<text x='400' y='28' text-anchor='middle' font-size='18'>" << title << "</text>\n";
    for (int i = 0; i <= 5; i++) {
        double v = maxY * i / 5, n = maxX * i / 5;
        f << "<line x1='" << L << "' y1='" << py(v) << "' x2='" << W - R << "' y2='" << py(v) << "' stroke='#ddd'/>\n"
          << "<text x='" << L - 8 << "' y='" << py(v) + 4 << "' text-anchor='end'>" << v << "</text>\n"
          << "<text x='" << px(n) << "' y='" << H - B + 20 << "' text-anchor='middle'>" << (long)n << "</text>\n";
    }
    f << "<text x='400' y='485' text-anchor='middle'>n (input size)</text>\n"
      << "<text x='18' y='250' text-anchor='middle' transform='rotate(-90 18 250)'>time (ms)</text>\n";
    for (size_t k = 0; k < s.size(); k++) {
        f << "<polyline fill='none' stroke-width='2.5' stroke='" << s[k].color << "' points='";
        for (size_t i = 0; i < x.size(); i++) f << px(x[i]) << "," << py(s[k].y[i]) << " ";
        f << "'/>\n<text x='" << L + 15 << "' y='" << T + 18 + 18 * k << "' fill='" << s[k].color << "'>"
          << s[k].name << "</text>\n";
    }
    f << "</svg>\n";
}
