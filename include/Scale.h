#pragma once
#include"AffineTransformations.h"

class Scale : public AffineTransformations {
public:
	Scale(int x, int y, float f);
	
	void transform(std::vector<std::unique_ptr<Entity>>& entityVector) const override;

private:
	int x, y;
	float f;
};