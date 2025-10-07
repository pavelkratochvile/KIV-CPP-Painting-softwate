#include "Canvas.h"
#include "args.h"
#include <vector>
#include <iostream>
#include <sstream>
#include <memory>
#include <fstream>
#include <algorithm>

Canvas::Canvas() = default;
Canvas::~Canvas() = default;

int Canvas::makeEntities(std::vector<std::string> content) {
    for (const std::string& s : content) {
        std::vector<std::string> words;
        std::istringstream iss(s);
        std::string word;

        while (iss >> word) {
            words.push_back(word);
        }
        if (addEntityAndTransformation(words)) {
            std::cout << "Chyba pri cteni souboru" << std::endl;
            return 1;
        }
    }
    std::cout << "Bylo zpracovano " << correctLines << " radku s instrukcemi." << std::endl;
    return 0;
}

int Canvas::addEntityAndTransformation(std::vector<std::string> words) {
    try {
        if (words[0] == "line") {
            float x1 = std::stof(words[1]);
            float y1 = std::stof(words[2]);
            float x2 = std::stof(words[3]);
            float y2 = std::stof(words[4]);
            if (x1 == x2 && y1 == y2) {
                std::cout << "Body usecky nesmi byt stejne!" << std::endl;
                return 1;
            }
            entityVector.push_back(std::make_unique<Line>(x1, y1, x2, y2));
            correctLines++;
        }
        else if (words[0] == "circle") {
            float x = std::stof(words[1]);
            float y = std::stof(words[2]);
            float r = std::stof(words[3]);
            if (r <= 0) {
                std::cout << "Polomer kruznice musí byt vetsi nez nula!" << std::endl;
                return 1;
            }
            entityVector.push_back(std::make_unique<Circle>(x, y, r));
            correctLines++;
        }
        else if (words[0] == "rect") {
            float x = std::stof(words[1]);
            float y = std::stof(words[2]);
            float w = std::stof(words[3]);
            float h = std::stof(words[4]);
            if (w <= 0 || h <= 0) {
                std::cout << "Strany obdelniku musi mit velikost!" << std::endl;
                return 1;
            }
            entityVector.push_back(std::make_unique<Rectangle>(x, y, w, h));
            correctLines++;
        }
        else if (words[0] == "translate") {
            int dx = std::stoi(words[1]);
            int dy = std::stoi(words[2]);
            
            std::for_each(entityVector.begin(), entityVector.end(),
                [dx, dy](std::unique_ptr<Entity>& entity) {
                    entity->translate(dx, dy);
                });
            correctLines++;
        }
        else if (words[0] == "rotate") {
            int dx = std::stoi(words[1]);
            int dy = std::stoi(words[2]);
            float a = std::stof(words[3]);
            std::for_each(entityVector.begin(), entityVector.end(),
                [dx, dy, a](std::unique_ptr<Entity>& entity) {
                    entity->rotate(dx, dy, a);
                });
            correctLines++;
        }
        else if (words[0] == "scale") {
            int dx = std::stoi(words[1]);
            int dy = std::stoi(words[2]);
            float f = std::stof(words[3]);
            std::for_each(entityVector.begin(), entityVector.end(),
                [dx, dy, f](std::unique_ptr<Entity>& entity) {
                    entity->scale(dx, dy, f);
                });
            if (f <= 0) {
                std::cout << "Instrukce skalovani musi mit nenulovy kladny koeficient!" << std::endl;
            }
            correctLines++;
        }
    }
    catch (const std::exception&) {
        return 1;
    }

    return 0;
}

int Canvas::writeEntitiesSVG(Args args) {
    std::ofstream file(args.outputFileName);
    
    if (!file.is_open()) {
        std::cerr << "Vystupni soubor se nepodarilo nacist!" << std::endl;
        return 1;
    }
    file << R"(<svg xmlns = "http://www.w3.org/2000/svg" width = ")" << args.x << R"(" height = ")" << args.y << R"(" style="background-color:#FFFFFF;">)" << std::endl;
    for (auto& entity : entityVector) {
        std::string line = entity->drawSVG();
        file << line << std::endl;
    }
    file << "</svg>" << std::endl;
    return 0;
}