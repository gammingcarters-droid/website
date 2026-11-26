#include "Roblox/Instance.h"
#include <algorithm>

namespace Roblox {

std::vector<InstancePtr>& Instance::globalInstances() {
    static std::vector<InstancePtr> v; return v;
}

std::vector<InstancePtr> Instance::GetChildren() const {
    std::vector<InstancePtr> out;
    for (auto& c : children_) if (c) out.push_back(c);
    return out;
}

std::vector<InstancePtr> Instance::GetDescendants() const {
    std::vector<InstancePtr> out;
    for (auto& c : children_) {
        if (!c) continue;
        out.push_back(c);
        auto d = c->GetDescendants();
        out.insert(out.end(), d.begin(), d.end());
    }
    return out;
}

InstancePtr Instance::FindFirstChild(const std::string& name, bool recursive) const {
    for (auto& c : children_) {
        if (c && c->Name == name) return c;
    }
    if (recursive) {
        for (auto& c : children_) {
            if (!c) continue;
            auto r = c->FindFirstChild(name, true);
            if (r) return r;
        }
    }
    return nullptr;
}

InstancePtr Instance::WaitForChild(const std::string& name, double timeout) const {
    (void)timeout;
    return FindFirstChild(name, false);
}

InstancePtr Instance::Clone() const {
    auto copy = std::make_shared<Instance>(*this);
    copy->Parent = nullptr;
    copy->children_.clear();
    for (auto& c : children_) if (c) copy->children_.push_back(c->Clone());
    return copy;
}

void Instance::Destroy() {
    if (Parent) {
        auto& sib = Parent->children_;
        sib.erase(std::remove(sib.begin(), sib.end(), shared_from_this()), sib.end());
        if (Parent->ChildRemoved) Parent->ChildRemoved(shared_from_this());
    }
    children_.clear();
}

void Instance::SetParent(Instance* p) {
    if (Parent) {
        auto& sib = Parent->children_;
        sib.erase(std::remove(sib.begin(), sib.end(), shared_from_this()), sib.end());
    }
    Parent = p;
    if (p) {
        p->children_.push_back(shared_from_this());
        if (p->ChildAdded) p->ChildAdded(shared_from_this());
    }
}

ReflectionRegistry& ReflectionRegistry::instance() {
    static ReflectionRegistry r; return r;
}
void ReflectionRegistry::registerClass(const ClassDescriptor& cd) { classes_[cd.name]=cd; }
const ClassDescriptor* ReflectionRegistry::getClass(const std::string& name) const {
    auto it = classes_.find(name); if (it==classes_.end()) return nullptr; return &it->second;
}
std::vector<std::string> ReflectionRegistry::classNames() const {
    std::vector<std::string> out; for (auto& kv: classes_) out.push_back(kv.first); return out;
}

}
