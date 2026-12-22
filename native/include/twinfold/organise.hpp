#pragma once
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

namespace twinfold {

    namespace fs = std::filesystem;

    // One planned move: a file and where it should go
    struct Move {
        fs::path from;
        fs::path to;
    };

    // Everything that organising a folder would do, worked out before anything moves
    struct Plan {
        fs::path root;
        std::vector<Move> moves;
    };

    // A move that couldn't be done, and why.
    struct Failure {
        Move move;
        std::error_code error;
    };

    // What happened when a plan was applied.
    struct ApplyResult {
        int moved = 0;
        std::vector<Failure> failures;
    };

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

    // Look at the files in root and decide where each one would go.
    // Read-only: nothing on disk changes. If root can't be read, ec says why.
    Plan planOrganise(const fs::path &root, std::error_code &ec);

    // Carry out a plan: create the folders and move the files.
    // Never overwrites. A file that can't be moved is recorded and the rest carry on.
    ApplyResult applyPlan(const Plan &plan);
}