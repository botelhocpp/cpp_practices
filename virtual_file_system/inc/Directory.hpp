#pragma once

#include <vector>

#include "Node.hpp"

class Directory final : public Node {
public:
    Directory(std::string const& name);

    void AddNode(std::shared_ptr<Node> node);

    std::size_t GetSize() const override;
    void Print(int depth = 0) const override;
    std::shared_ptr<Node> Find(std::string const& name) override;

private:
    std::vector<std::shared_ptr<Node>> children_;
};
