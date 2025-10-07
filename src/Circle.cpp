#include"Circle.h"
#include<string>
#include<cmath>
#include<sstream>

constexpr float MY_PI = 3.14159265359f;

Circle::Circle(float x, float y, float r) {
    this->x = x;
    this->y = y;
    this->r = r;
}
std::string Circle::drawSVG() const {
    std::stringstream ss;
    ss << R"(<circle cx=")" << this->x << R"(" cy=")" << this->y << R"(" r=")" << this->r << R"(" fill="none" stroke="#000000" stroke-width="2"/>)";
    return ss.str();
}
void Circle::drawPGM(std::vector<std::vector<int>>& intMap) const{
    int x0 = static_cast<int>(std::round(x));
    int y0 = static_cast<int>(std::round(y));
    int r0 = static_cast<int>(std::round(r));

    for (int thick = 0; thick < 2; ++thick) {
        int rr = r0 - thick;
        if (rr <= 0) break;
        int xh = -rr;
        int yh = 0;
        int err = 2 - 2 * rr;
        do {
            if (y0 + yh >= 0 && y0 + yh < intMap.size() && x0 - xh >= 0 && x0 - xh < intMap[0].size())
                intMap[y0 + yh][x0 - xh] = 0;
            if (y0 - yh >= 0 && y0 - yh < intMap.size() && x0 - xh >= 0 && x0 - xh < intMap[0].size())
                intMap[y0 - yh][x0 - xh] = 0;
            if (y0 + yh >= 0 && y0 + yh < intMap.size() && x0 + xh >= 0 && x0 + xh < intMap[0].size())
                intMap[y0 + yh][x0 + xh] = 0;
            if (y0 - yh >= 0 && y0 - yh < intMap.size() && x0 + xh >= 0 && x0 + xh < intMap[0].size())
                intMap[y0 - yh][x0 + xh] = 0;

            if (y0 + xh >= 0 && y0 + xh < intMap.size() && x0 + yh >= 0 && x0 + yh < intMap[0].size())
                intMap[y0 + xh][x0 + yh] = 0;
            if (y0 + xh >= 0 && y0 + xh < intMap.size() && x0 - yh >= 0 && x0 - yh < intMap[0].size())
                intMap[y0 + xh][x0 - yh] = 0;
            if (y0 - xh >= 0 && y0 - xh < intMap.size() && x0 + yh >= 0 && x0 + yh < intMap[0].size())
                intMap[y0 - xh][x0 + yh] = 0;
            if (y0 - xh >= 0 && y0 - xh < intMap.size() && x0 - yh >= 0 && x0 - yh < intMap[0].size())
                intMap[y0 - xh][x0 - yh] = 0;
            int r0_tmp = err;
            if (r0_tmp <= yh) err += ++yh * 2 + 1;
            if (r0_tmp > xh || err > yh) err += ++xh * 2 + 1;
        } while (xh < 0);
    }
}
void Circle::translate(int dx, int dy) {
    x += dx;
    y += dy;
}
void Circle::rotate(int cx, int cy, float a) {
    float deg = a * MY_PI / 180.0f;
    float s = std::sin(deg);
    float c = std::cos(deg);
    float nx = cx + (x - cx) * c - (y - cy) * s;
    float ny = cy + (x - cx) * s + (y - cy) * c;
    x = nx;
    y = ny;
}
void Circle::scale(int cx, int cy, float f) {
    x = cx + (x - cx) * f;
    y = cy + (y - cy) * f;
    r *= f;
}
