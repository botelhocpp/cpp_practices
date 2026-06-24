#include "File.hpp"
#include "Directory.hpp"

#include <print>

int main() {
    auto root = std::make_shared<Directory>("C:");

    auto config = std::make_shared<File>("config.sys", 100);
    root->AddNode(std::move(config));

    auto docs = std::make_shared<Directory>("Documents");
    root->AddNode(docs);

    auto curriculum = std::make_shared<File>("curriculum.pdf", 2500);
    docs->AddNode(std::move(curriculum));

    auto photo = std::make_shared<File>("photo.png", 500);
    docs->AddNode(std::move(photo));

    std::print("total size: {}\n", root->GetSize());

    root->Print();

    auto file = root->Find("curriculum.pdf");
    
    if(file) {
        std::print("file: {}\n", file->GetName());
    }

    std::print("{}\n", root->GetAbsolutePath());
    std::print("{}\n", docs->GetAbsolutePath());
}