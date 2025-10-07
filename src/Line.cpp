#include"Line.h"
#include<iostream>
#include<cmath>
#include<sstream>
#include<string>

/*Uložená kostanta èísla PI.*/
constexpr float MY_PI = 3.14159265359f;

/*Tøída reprezentující úseèku.*/
Line::Line(float x1, float y1, float x2, float y2) {
	this->x1 = x1;
	this->y1 = y1;
	this->x2 = x2;
	this->y2 = y2;
}

/*Výpis do SVG*/
std::string Line::drawSVG() const {
    std::stringstream ss;
    ss << R"(<line x1=")" << x1 << R"(" y1=")" << y1 << R"(" x2=")" << x2 << R"(" y2=")" << y2 << R"(" stroke="#000000" stroke-width="2"/>)";
    return ss.str();
}
/*Vykreslení do SVG*/
void Line::drawPGM(std::vector<std::vector<int>>& intMap) const {
    /*Kopie pùvodních souøadnic*/
    int x_1 = static_cast<int>(std::round(x1));
    int y_1 = static_cast<int>(std::round(y1));
    int x_2 = static_cast<int>(std::round(x2));
    int y_2 = static_cast<int>(std::round(y2));

    /*Smìrnice a smìr posunu ve smìrech x a y.*/
    int dx = std::abs(x_2 - x_1);
    int dy = std::abs(y_2 - y_1);
    int sx = (x_1 < x_2) ? 1 : -1;
    int sy = (y_1 < y_2) ? 1 : -1;
    int err = dx - dy;


    bool horizontal = dx >= dy;

    while (true) {
        /*Vykresli hlavní bod*/
        if (y_1 >= 0 && y_1 < intMap.size() && x_1 >= 0 && x_1 < intMap[y_1].size()) {
            intMap[y_1][x_1] = 0;
        }
        /*Vykresli druhý bod pouze pokud je mezi poèáteèním a koncovým bodem*/
        if (horizontal) {
            /*Tlouška ve svislém smìru*/
            int y2 = y_1 + 1;
            if (sy > 0 ? (y_1 < y_2) : (y_1 > y_2)) {
                if (y2 >= 0 && y2 < intMap.size() && x_1 >= 0 && x_1 < intMap[y2].size())
                    intMap[y2][x_1] = 0;
            }
        }
        else {
            /*Tlouška ve vodorovném smìru*/
            int x2 = x_1 + 1;
            if (sx > 0 ? (x_1 < x_2) : (x_1 > x_2)) {
                if (y_1 >= 0 && y_1 < intMap.size() && x2 >= 0 && x2 < intMap[y_1].size())
                    intMap[y_1][x2] = 0;
            }
        }

        if (x_1 == x_2 && y_1 == y_2) {
            break;
        }
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x_1 += sx; }
        if (e2 < dx) { err += dx; y_1 += sy; }
    }

    return;
}
void Line::translate(int dx, int dy) {
    x1 += dx;
    y1 += dy;
    x2 += dx;
    y2 += dy;
}
void Line::rotate(int cx, int cy, float a) {
    float deg = a * MY_PI / 180.0f;
    float s = std::sin(deg);
    float c = std::cos(deg);

    float nx1 = cx + (x1 - cx) * c - (y1 - cy) * s;
    float ny1 = cy + (x1 - cx) * s + (y1 - cy) * c;
    float nx2 = cx + (x2 - cx) * c - (y2 - cy) * s;
    float ny2 = cy + (x2 - cx) * s + (y2 - cy) * c;

    x1 = nx1;
    y1 = ny1;
    x2 = nx2;
    y2 = ny2;
}
void Line::scale(int cx, int cy, float f) {
    x1 = cx + (x1 - cx) * f;
    y1 = cy + (y1 - cy) * f;
    x2 = cx + (x2 - cx) * f;
    y2 = cy + (y2 - cy) * f;
}