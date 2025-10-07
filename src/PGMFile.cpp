#include"PGMFile.h"
#include<fstream>

PGMFile::PGMFile(Args& a) {
	intMap.resize(a.y, std::vector<int>(a.x, 255));
	this->args = a;
}

int PGMFile::writeEntitiesPGM(std::vector<std::unique_ptr<Entity>>& entities) {
	std::ofstream file(this->args.outputFileName);

	if (!file.is_open()) {
		std::cerr << "Vystupni soubor se nepodarilo nacist!" << std::endl;
		return 1;
	}

	for (auto& entity : entities) {
		entity->drawPGM(intMap);
	}

	
	file << "P2" << std::endl;
	file << args.x << " " << args.y << std::endl;
	file << 255 << std::endl;
	for (std::vector<int> line : intMap) {
		for (int pixel : line) {
			file << pixel << " ";
		}
		file << std::endl;
	}
	return 0;
}