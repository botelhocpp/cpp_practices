#pragma once

#include <string>
#include <memory>

class Node : public std::enable_shared_from_this<Node> {
public:
    Node(std::string const& name);
    virtual ~Node();

    std::string const& GetName() const;
    std::weak_ptr<Node> const& GetParent() const;

    std::string GetAbsolutePath() const;

    void SetParent(std::weak_ptr<Node> node_ptr);

    virtual size_t GetSize() const = 0;
    virtual void Print(int depth = 0) const = 0;
    virtual std::shared_ptr<Node> Find(std::string const& name) = 0;

    std::shared_ptr<Node> GetPtr();

protected:
    std::string name_;
    std::weak_ptr<Node> parent_;
};
