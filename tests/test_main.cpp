#include "Roblox/DataTypes.h"
#include "Roblox/CFrame.h"
#include "Roblox/Instance.h"
#include "Roblox/SerializationXml.h"
#include <cassert>
#include <iostream>
#include <filesystem>

int main() {
    using namespace Roblox;
    // Vector3
    Vector3 a(1,2,3), b(4,5,6);
    auto c = a + b;
    assert(c.x==5 && c.y==7 && c.z==9);
    assert(a.Magnitude() > 0);
    // CFrame
    CFrame cf(Vector3(0,0,0), Vector3(0,0,10));
    Vector3 v = cf * Vector3(0,0,1);
    (void)v;
    // Instance tree
    auto root = std::make_shared<Instance>("Workspace");
    auto child = std::make_shared<Instance>("Part");
    child->SetParent(root.get());
    assert(root->GetChildren().size()==1);
    assert(root->FindFirstChild("Part") != nullptr);
    // serialization
    std::filesystem::create_directories("/tmp/kilo2");
    std::string path="/tmp/kilo2/test.rbxlx";
    assert(SerializeXML(root.get(), path));
    auto loaded = DeserializeXML(path);
    assert(loaded && loaded->Name=="Workspace");
    std::cout << "All tests passed\n";
    return 0;
}
