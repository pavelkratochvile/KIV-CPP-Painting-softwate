#include"parser.h"
#include"args.h"
#include<fstream>
#include<string>
#include<cctype>
constexpr int ARGUMENTS_COUNT = 4;

Parser::Parser() {
	
}

Parser::~Parser() {

}

bool isNumber(std::string s) {
	if (s.size() == 0) {
		return false;
	}
	for (char c : s) {
		if (!std::isdigit(static_cast<unsigned char>(c))) {
			return false;
		}
	}
	return true;
}

int Parser::parseCmd(int argc, char** argv, Args &args) {
	if (argc != ARGUMENTS_COUNT) {
		std::cerr << "Nebyl zadan spravny pocet argumentu!" << std::endl;
		return 1;
	}

	args.inputFileName = argv[1];
	args.outputFileName = argv[2];

	args.svg = (args.outputFileName.find("svg") != std::string::npos);
	
	std::string dimension = argv[3];
	size_t position = dimension.find("x");
	
	if (position == std::string::npos) {
		std::cerr << "Byl zadan spatny format rozmeru platna!" << std::endl;
		return 1;
	}

	std::string lStr = dimension.substr(0, position);
	std::string rStr = dimension.substr(position + 1);

	if (!isNumber(lStr) || !isNumber(rStr)) {
		std::cerr << "Byl zadan spatny format rozmeru platna!" << std::endl;
		return 1;
	}

	try {
		args.x = std::stoi(lStr);
		args.y = std::stoi(rStr);
	}
	catch (const std::invalid_argument&) {
		std::cerr << "Byl zadan spatny format rozmeru platna!" << std::endl;
		return 1;
	}
	
	if (args.x <= 0 || args.y <= 0) {
		std::cerr << "Byl zadan spatny format rozmeru platna!" << std::endl;
		return 1;
	}
	return 0;

}

int Parser::parseInputFile(std::string fileName, std::vector<std::string> &inputFileContent) {
	std::ifstream file(fileName);
	if (!file.is_open()) {
		std::cerr << "Vstupni soubor se nepodarilo nacist!" << std::endl;
		return 1;
	}
	std::string line;

	while (std::getline(file, line)) {
		size_t position = line.find("#");
		if (position == std::string::npos) {
			inputFileContent.push_back(line);
		}
		else {
			inputFileContent.push_back(line.substr(0, position));
		}
	}
	file.close();

	if (inputFileContent.size() == 0) {
		std::cerr << "Soubor neobsahuje data" << std::endl;
		return 1;
	}
	return 0;
}