#include"Rotate.h"
#include<memory>
#include"Entity.h"
#include<vector>

Rotate::Rotate(int x, int y, float a) {
	this->x = y;
	this->y = y;
	this->a = a;
}
void Rotate::transform(std::vector<std::unique_ptr<Entity>>& entityVector) const {
	/*NIY*/
}