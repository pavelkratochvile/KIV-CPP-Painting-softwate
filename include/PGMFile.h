#pragma once
#include<vector>
#include"Entity.h"
#include<memory>
#include"args.h"

/*Tøída pro uložení a práci s PGM souborem.*/
class PGMFile {
public:	
	PGMFile(Args& args);
	~PGMFile() = default;
	/*Metoda pro zápis entit do PGM souboru.*/
	int writeEntitiesPGM(std::vector<std::unique_ptr<Entity>>& entities);
	/*Plátno PGM souboru.*/
	std::vector<std::vector<int>> intMap;
private:	
	/*Parametry pøíkazové øádky.*/
	Args args;
};