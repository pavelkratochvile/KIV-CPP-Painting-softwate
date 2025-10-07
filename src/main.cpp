#include "parser.h"
#include "args.h"
#include "Canvas.h"
#include "PGMFile.h"
#include<vector>
#include<iostream>

int main(int argc, char** argv) {
	std::vector<std::string> inputFileContent;
	
	Args args;
	Parser parser;
	Canvas canvas;
	
	if (parser.parseCmd(argc, argv, args)) {
		return 1;
	}
	PGMFile pgmFile(args);

	if (parser.parseInputFile(args.inputFileName, inputFileContent)) {
		return 1;
	}
	if (canvas.makeEntities(inputFileContent)) {
		return 1;
	}

	if (args.svg) {
		if (canvas.writeEntitiesSVG(args)) {
			return 1;
		}
	}
	else {
		if (pgmFile.writeEntitiesPGM(canvas.entityVector)) {
			return 1;
		}
	}

	return 0;
}