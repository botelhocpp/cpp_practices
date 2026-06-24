#include "Node.hpp"

#include <print>

Node::Node(std::string const& name) : name_(name) {}
    
Node::~Node() {
    std::println("deleting node: [{}]", this->name_);
}

void Node::SetParent(std::weak_ptr<Node> node_ptr) {
    this->parent_ = node_ptr;
}

std::string const& Node::GetName() const {
    return this->name_;
}

std::weak_ptr<Node> const& Node::GetParent() const {
    return this->parent_;
}

std::string Node::GetAbsolutePath() const {
    std::string absolute_path;

    if(auto parent_ptr = parent_.lock()) {
        absolute_path += parent_ptr->GetAbsolutePath() + "/";
    }

    absolute_path += name_;
    
    return absolute_path;
}

std::shared_ptr<Node> Node::GetPtr() {
    return shared_from_this();
}
