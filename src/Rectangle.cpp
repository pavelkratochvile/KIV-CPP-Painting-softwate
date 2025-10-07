#include"Rectangle.h"
#include<cmath>
#include<iostream>
#include<sstream> 
#include<algorithm>
#include<utility>
#include<vector>


constexpr float MY_PI = 3.14159265359f;

Rectangle::Rectangle(float x, float y, float w, float h) {
	this->x = x;
	this->y = y;
	this->w = w;
	this->h = h;
}
std::string Rectangle::drawSVG() const {
    std::stringstream ss;
    ss << R"(<rect x=")" << x << R"(" y=")" << y << R"(" width=")" << w << R"(" height=")" << h << R"(" fill="none" stroke="#000000" stroke-width="2"/>)";
    return ss.str();
}
void Rectangle::drawPGM(std::vector<std::vector<int>>& intMap) const {
    int x0 = static_cast<int>(std::round(this->x));
    int y0 = static_cast<int>(std::round(this->y));
    int x1 = static_cast<int>(std::round(this->x + w));
    int y1 = static_cast<int>(std::round(this->y + h));

    for (int x = x0; x <= x1; ++x) {
        // Horní hrana - 2px
        if (y0 >= 0 && y0 < intMap.size() && x >= 0 && x < intMap[y0].size())
            intMap[y0][x] = 0;
        if (y0 + 1 >= 0 && y0 + 1 < intMap.size() && x >= 0 && x < intMap[y0 + 1].size())
            intMap[y0 + 1][x] = 0;
    }
    for (int x = x0; x <= x1; ++x) {
        // Dolní hrana - 2px
        if (y1 >= 0 && y1 < intMap.size() && x >= 0 && x < intMap[y1].size())
            intMap[y1][x] = 0;
        if (y1 - 1 >= 0 && y1 - 1 < intMap.size() && x >= 0 && x < intMap[y1 - 1].size())
            intMap[y1 - 1][x] = 0;
    }
    for (int y = y0; y <= y1; ++y) {
        // Levá hrana - 2px
        if (y >= 0 && y < intMap.size() && x0 >= 0 && x0 < intMap[y].size())
            intMap[y][x0] = 0;
        if (y >= 0 && y < intMap.size() && x0 + 1 >= 0 && x0 + 1 < intMap[y].size())
            intMap[y][x0 + 1] = 0;
    }
    for (int y = y0; y <= y1; ++y) {
        // Pravá hrana - 2px
        if (y >= 0 && y < intMap.size() && x1 >= 0 && x1 < intMap[y].size())
            intMap[y][x1] = 0;
        if (y >= 0 && y < intMap.size() && x1 - 1 >= 0 && x1 - 1 < intMap[y].size())
            intMap[y][x1 - 1] = 0;
    }
}
void Rectangle::translate(int dx, int dy) {
    x += dx;
    y += dy;
}
void Rectangle::rotate(int cx, int cy, float a) {
    float rad = a * MY_PI / 180.0f;

    std::vector<std::pair<float, float>> corners = {
        {x, y},
        {x + w, y},
        {x + w, y + h},
        {x, y + h}
    };

    float min_x = 1e9, min_y = 1e9;
    float max_x = -1e9, max_y = -1e9;

    for (auto& p : corners) {
        float dx = p.first - cx;
        float dy = p.second - cy;

        float new_x = cx + dx * cos(rad) - dy * sin(rad);
        float new_y = cy + dx * sin(rad) + dy * cos(rad);

        min_x = std::min(min_x, new_x);
        min_y = std::min(min_y, new_y);
        max_x = std::max(max_x, new_x);
        max_y = std::max(max_y, new_y);
    }

    x = min_x;
    y = min_y;
    w = max_x - min_x;
    h = max_y - min_y;
}
void Rectangle::scale(int cx, int cy, float f) {
    float centerX = x + w / 2.0f;
    float centerY = y + h / 2.0f;

    float newCenterX = cx + (centerX - cx) * f;
    float newCenterY = cy + (centerY - cy) * f;

    w = w * f;
    h = h * f;

    x = newCenterX - w / 2.0f;
    y = newCenterY - h / 2.0f;
}