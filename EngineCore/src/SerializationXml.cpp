#include "Roblox/SerializationXml.h"
#include <pugixml.hpp>
#include <fstream>

namespace Roblox {

static void writeItem(pugi::xml_node parent, const Instance* inst) {
    auto item = parent.append_child("Item");
    item.append_attribute("class") = inst->ClassName().c_str();
    item.append_attribute("referent") = ("RBX" + std::to_string((size_t)inst)).c_str();
    auto props = item.append_child("Properties");
    auto nameN = props.append_child("string"); nameN.append_attribute("name")="Name"; nameN.text().set(inst->Name.c_str());
    for (auto& c : inst->GetChildren()) writeItem(item, c.get());
}

bool SerializeXML(const Instance* root, const std::string& path) {
    pugi::xml_document doc;
    auto roblox = doc.append_child("roblox");
    roblox.append_attribute("xmlns:xmime") = "http://www.w3.org/2005/05/xmlmime";
    roblox.append_attribute("xmlns:xsi") = "http://www.w3.org/2001/XMLSchema-instance";
    roblox.append_attribute("xsi:noNamespaceSchemaLocation") = "http://www.roblox.com/roblox.xsd";
    roblox.append_attribute("version") = "4";
    if (root) writeItem(roblox, root);
    return doc.save_file(path.c_str());
}

InstancePtr DeserializeXML(const std::string& path) {
    pugi::xml_document doc;
    if (!doc.load_file(path.c_str())) return nullptr;
    auto roblox = doc.child("roblox");
    auto item = roblox.child("Item");
    if (!item) return nullptr;
    auto inst = std::make_shared<Instance>(item.child("Properties").child("string").text().as_string());
    return inst;
}

}
