#pragma once
#include <iostream>
#include <vector>

/*Tøída reprezentující argumenty pøíkazové øádky.*/
class Args {
public:
	Args() {}
	~Args(){}
	
	/*Jméno vstupního souboru*/
	std::string inputFileName;
	/*Jméno výstupního souboru*/
	std::string outputFileName;
	/*Šíøka plátna*/
	int x = 0;
	/*Výška plátna*/
	int y = 0;
	/*true = výstupní soubor je SVG, false = výstupní soubor je PGM*/
	bool svg = true;
};