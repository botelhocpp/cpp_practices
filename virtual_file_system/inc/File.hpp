#pragma once

#include "Node.hpp"

class File final : public Node {
public:
    File(std::string const& name, std::size_t size);

    std::size_t GetSize() const override;
    void Print(int depth = 0) const override;
    std::shared_ptr<Node> Find(std::string const& name) override;

private:
    std::size_t size_;
};
