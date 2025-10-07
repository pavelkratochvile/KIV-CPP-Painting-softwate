#pragma once
#include<memory>
#include"Entity.h"
#include<vector>

class AffineTransformations {
public:
	virtual ~AffineTransformations() = default;
	virtual void transform(std::vector<std::unique_ptr<Entity>>& entityVector) const = 0;
};