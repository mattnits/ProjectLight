#include <string>
#include <iostream>
#include <fstream>
#include "../../src/Logs/Logs.h"
#include <glm/glm.hpp>
#include <vector>

class WorldObject;

void WorldReader(std::string file, std::vector<WorldObject*>* worldObjects);
void ProjectLightWorldReader(std::ifstream& filePtr, std::vector<WorldObject*>* worldObjects);