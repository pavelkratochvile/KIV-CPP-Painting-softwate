#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Entity.h"
#include "Rectangle.h"
#include "Circle.h"
#include "Line.h"
#include "args.h"

class Canvas {
public:
    Canvas();
    ~Canvas();

    int makeEntities(std::vector<std::string> content);
    int addEntityAndTransformation(std::vector<std::string> words);
    int writeEntitiesSVG(Args args);
    std::vector<std::unique_ptr<Entity>> entityVector;
private:
    int correctLines = 0;
};