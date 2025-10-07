#pragma once
#include"Entity.h"

/*Tøída reprezentující Entitu obdélníku*/
class Rectangle : public Entity {
public:
    Rectangle(float x, float y, float w, float h);

    /*Metoda pro výpis reprezentace obdélníku v SVG formátu.*/
    std::string drawSVG() const override;
    /*Metoda vykreslí obdélník do pole int... (PGM formát).*/
    void drawPGM(std::vector<std::vector<int>>& intMap) const override;

    /*Posun*/
    void translate(int x, int y) override;
    /*Rotace*/
    void rotate(int x, int y, float a) override;
    /*Škálování*/
    void scale(int x, int y, float f) override;

private:
    /*Levý horní roh, šíøka a výška obdélníku ve 2D prostoru.*/
    float x, y, w, h;
};