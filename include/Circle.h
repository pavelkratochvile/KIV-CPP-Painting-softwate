#pragma once
#include "Entity.h"

class Circle : public Entity {
public:
    Circle(float x, float y, float r);

    std::string drawSVG() const override;
    void drawPGM(std::vector<std::vector<int>>& intMap) const override;

    void translate(int x, int y) override;
    void rotate(int x, int y, float a) override;
    void scale(int x, int y, float f) override;

private:
    float x, y, r;
};
