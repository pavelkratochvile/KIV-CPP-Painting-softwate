#pragma once
#include<iostream>
#include "args.h"

class Parser {
public:
	Parser();
	~Parser();
	int parseCmd(int argc, char** argv, Args &args);
	int parseInputFile(std::string name, std::vector<std::string> &inputFileContent);
};