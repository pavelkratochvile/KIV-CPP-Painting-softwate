#pragma once
#include<iostream>
#include<vector>

class Entity {
public:
	virtual ~Entity() = default;
	
	virtual std::string drawSVG() const = 0;
	virtual void drawPGM(std::vector<std::vector<int>>& intMap) const = 0;
	
	virtual void translate(int x, int y) = 0;
	virtual void rotate(int x, int y, float a) = 0;
	virtual void scale(int x, int y, float f) = 0;
};