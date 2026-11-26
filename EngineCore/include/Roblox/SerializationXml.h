#pragma once
#include "Roblox/Instance.h"
#include <string>

namespace Roblox {

bool SerializeXML(const Instance* root, const std::string& path);
InstancePtr DeserializeXML(const std::string& path);

}
