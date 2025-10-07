#include"Scale.h"
#include<memory>
#include"Entity.h"
#include<vector>

Scale::Scale(int x, int y, float f) {
	this->x = x;
	this->y = y;
	this->f = f;
}
void Scale::transform(std::vector<std::unique_ptr<Entity>>& entityVector) const {
	/*NIY*/
}