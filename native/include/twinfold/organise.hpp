#pragma once
#include <filesystem>
#include <string>
#include <system_error>

namespace twinfold {

    namespace fs = std::filesystem;

    /* 
    Category folder for a file, by extension:
    "Images", "Documents", ... or "Other".
    */
    std::string categoryFor(const fs::path &file);

    // folder/name.ext, or "name (1).ext"... if that already exists.
    fs::path uniqueDestination(const fs::path &folder, 
        const fs::path &file
    );

    // Move a file, falling back to copy + delete across drives. Never overwrites.
    bool moveFile(const fs::path &from, 
        const fs::path &to, 
        std::error_code &ec
    );

    // True for dot-files such as .DS_Store.
    bool isHidden(const fs::path &file);
}