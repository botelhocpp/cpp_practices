#include "Directory.hpp"

#include <iostream>

Directory::Directory(std::string const& name) 
    : Node(name) {}

void Directory::AddNode(std::shared_ptr<Node> node) {
    std::weak_ptr directory_node = this->GetPtr();

    node->SetParent(directory_node);
    children_.push_back(std::move(node));
}

std::shared_ptr<Node> Directory::Find(std::string const& name) {
    if(this->name_ == name) {
        return this->GetPtr();
    }

    for(auto const& node : children_) {
        auto node_ptr = node->Find(name);

        if(node_ptr) {
            return node_ptr;
        }
    }

    return nullptr;
}

std::size_t Directory::GetSize() const {
    std::size_t size = 0;

    for(auto const& node : children_) {
        size += node->GetSize();
    }

    return size;
}

void Directory::Print(int depth) const {
    std::cout << std::string(depth, '\t') << this->name_ << "\n";

    for(auto const& node : children_) {
        node->Print(depth + 1);
    }
}
