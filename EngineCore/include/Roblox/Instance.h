#pragma once
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <unordered_map>

namespace Roblox {

class Instance;
using InstancePtr = std::shared_ptr<Instance>;

class Instance : public std::enable_shared_from_this<Instance> {
public:
    std::string Name;
    bool Archivable = true;
    Instance* Parent = nullptr;
    Instance(const std::string& name="Instance"): Name(name) {}
    virtual ~Instance() = default;
    virtual std::string ClassName() const { return "Instance"; }
    std::vector<InstancePtr> GetChildren() const;
    std::vector<InstancePtr> GetDescendants() const;
    InstancePtr FindFirstChild(const std::string& name, bool recursive=false) const;
    InstancePtr WaitForChild(const std::string& name, double timeout=5.0) const;
    InstancePtr Clone() const;
    void Destroy();
    void SetParent(Instance* p);
    // events (stubs as callbacks)
    std::function<void()> Changed;
    std::function<void(InstancePtr)> ChildAdded;
    std::function<void(InstancePtr)> ChildRemoved;
protected:
    std::vector<InstancePtr> children_;
    static std::vector<InstancePtr>& globalInstances();
};

// Reflection
struct PropertyDescriptor {
    std::string name;
    std::string type;
    std::function<std::string(Instance*)> getter;
    std::function<void(Instance*,const std::string&)> setter;
};

struct ClassDescriptor {
    std::string name;
    std::string superclass;
    std::vector<PropertyDescriptor> properties;
};

class ReflectionRegistry {
public:
    static ReflectionRegistry& instance();
    void registerClass(const ClassDescriptor& cd);
    const ClassDescriptor* getClass(const std::string& name) const;
    std::vector<std::string> classNames() const;
private:
    std::unordered_map<std::string, ClassDescriptor> classes_;
};

#define RBX_CLASS(ClassName, Super) \
  struct ClassName##DescriptorInit { ClassName##DescriptorInit(); }; \
  static ClassName##DescriptorInit _##ClassName##DescriptorInit;

}
