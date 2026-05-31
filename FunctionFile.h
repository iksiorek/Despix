#pragma once
#include <string>
#include <vector>

class ContainerEntry;
class GameWindow;

class FunctionFile {
public:
     void Save(const std::vector<ContainerEntry*>& list, const char* path);
     void Load(std::vector<ContainerEntry*>& list, GameWindow& gw, const char* path);
};
