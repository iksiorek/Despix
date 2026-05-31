#include "FunctionFile.h"
#include "ContainerEntry.h"
#include "GameWindow.h"
#include "Objects/TextInputField.h"
#include <fstream>

void FunctionFile::Save(const std::vector<ContainerEntry*>& list, const char* path) {
    std::ofstream file(path);
    for (auto* entry : list)
        file << entry->InputFunction->GetText() << "\n";
}

void FunctionFile::Load(std::vector<ContainerEntry*>& list, GameWindow& gw, const char* path) {
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        ContainerEntry* entry = new ContainerEntry(gw);
        entry->InputFunction->SetText(line);
        list.push_back(entry);
    }
}
