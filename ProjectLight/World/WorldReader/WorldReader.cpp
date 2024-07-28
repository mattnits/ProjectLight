#include "WorldReader.h"
#include "../WorldObject.h"


void WorldReader(std::string file, std::vector<WorldObject*>* worldObjects) {
    std::ifstream filePtr; 
    filePtr.open(file);

    if (!filePtr.is_open()) {
        std::string s("Error opening file '%s'", file.c_str());
        Logs::CreateLog(s, Error);
        return;
    }

    ProjectLightWorldReader(filePtr, worldObjects);
}

void ProjectLightWorldReader(std::ifstream& filePtr, std::vector<WorldObject*>* worldObjects) {
    bool decimal = false;
    int tileIndex = 0;
    int numChar = 0;
    int parsedInt = 0;
    float parsedFloat = 0.0f;
    
    int tileNumber = 0;
    glm::vec3 position(0.0f);
    char ch = filePtr.get();
    char lastChar = ch;

    while (ch != EOF) {
        
        numChar = ch;
        if (ch == ')') {
            if (tileIndex == 3) {
                position.z = (parsedFloat / 10);
            }
            std::cout << tileNumber << " => " << position.x << " " <<  position.y << " " << position.z << "\n";
            parsedFloat = 0.0f;
            parsedInt = 0;
            tileNumber = 0;
            decimal = false;
            tileIndex = 0;
        }
        else if (ch == ',' && lastChar != ')') {
            switch (tileIndex) {
                case 0:
                    tileNumber = parsedInt;
                    parsedInt = 0;
                    tileIndex++;
                    decimal = true;
                    break;
                case 1:
                    position.x = (parsedFloat / 10);
                    parsedFloat = 0.0f;
                    parsedInt = 0;
                    tileIndex++;
                    break;
                case 2:
                    position.y = (parsedFloat / 10);
                    parsedFloat = 0.0f;
                    parsedInt = 0;
                    tileIndex++;
                    break;
            };
        }
        else if (numChar - '0' >= 0 && numChar - '0' <= 9) {
            if (!decimal) {
                parsedInt = parsedInt * 10 + (numChar - '0');
            } else {
                parsedFloat = parsedFloat * 10 + (numChar - '0');
            }
        }
        lastChar = ch;
        ch = filePtr.get();
    }
    filePtr.close();
}