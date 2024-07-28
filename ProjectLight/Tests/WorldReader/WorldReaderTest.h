#include "../../World/WorldReader/WorldReader.h"
#include <filesystem>

bool WorldReaderTest() {
    std::vector<WorldObject*> t;
    std::filesystem::path directoryPath = std::filesystem::current_path();
    std::string font_name = directoryPath.generic_string() + "/Tests/WorldReader/WorldTest.plw";
    WorldReader(font_name, &t);

    return true;
}