#pragma once
#include"AffineTransformations.h"
#include<memory>
#include"Entity.h"
#include<vector>

class Rotate : public AffineTransformations {
public:
	Rotate(int x, int y, float a);

	void transform(std::vector<std::unique_ptr<Entity>>& entityVector) const override;

private:
	int x, y;
	float a;
};