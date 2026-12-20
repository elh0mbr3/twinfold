#include "twinfold/organise.hpp"

#include <iostream>
#include <string>
#include <system_error>
#include <vector>

using namespace twinfold;

int main(int argc, char *argv[]) {
    if (argc < 2) { 
        std::cout << "Usage: organizer <folder>\n";
        return 1;
    }

    if (!fs::is_directory(argv[1])) {
        std::cerr << "The specified folder doesn't exist or isn't a folder.\n";
        return 1;
    }

    fs::path root = argv[1];
    std::vector<fs::path> files;
    std::error_code dir_ec;
    fs::directory_iterator folder(root, dir_ec);

    if (dir_ec) {
        std::cerr << "Couldn't open " << root << ": " << dir_ec.message() << "\n";
        return 1;
    }

    for (const auto &entry : folder) {
        if (entry.is_regular_file() && !isHidden(entry.path())) {
            files.push_back(entry.path());
        }
    }

    if (files.empty()) {
        std::cout << "Nothing to organise.\n";
        return 0;
    }

    if (argc >= 3 && std::string(argv[2]) == "--view-only") {
        for (auto &file : files) {
            fs::path target = root / categoryFor(file);
            fs::path destination = uniqueDestination(target, file);
            std::cout << file.filename() << " -> " << destination << "\n";
        }
        return 0;
    }

    for (auto &file : files) {
        fs::path target = root / categoryFor(file);
        fs::path destination = uniqueDestination(target, file);

        std::error_code ec;
        fs::create_directories(target, ec);
        if (ec) {
            std::cerr << "Couldn't create " << target << ": " << ec.message() << "\n";
            continue;
        }

        if (!moveFile(file, destination, ec)) {
            std::cerr << "Couldn't move " << file.filename() << ": " << ec.message() << "\n";
            continue;
        }

        std::cout << file.filename() << " -> " << destination << "\n";
    }

    return 0;
}