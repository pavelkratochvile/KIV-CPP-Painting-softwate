#pragma once
#include"Entity.h"

class Line : public Entity {
public:
	Line(float x1, float y1, float x2, float y2);
	
	std::string drawSVG() const override;
	void drawPGM(std::vector<std::vector<int>>& intMap) const override;

	void translate(int x, int y) override;
	void rotate(int x, int y, float a) override;
	void scale(int x, int y, float f) override;

private:
	float x1, y1, x2, y2;
};