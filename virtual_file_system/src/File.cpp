#include "File.hpp"

#include <iostream>

File::File(std::string const& name, std::size_t size)
    : Node(name), size_(size)  {}

std::size_t File::GetSize() const {
    return this->size_;
}

void File::Print(int depth) const {
    std::cout << std::string(depth, '\t') << this->name_ << "\n";
}

std::shared_ptr<Node> File::Find(std::string const& name) {
    return (this->name_ == name) ? this->GetPtr() : nullptr;
}
