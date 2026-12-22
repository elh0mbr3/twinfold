#include "twinfold/organise.hpp"

#include <iostream>
#include <string>
#include <system_error>

using namespace twinfold;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cout << "Usage: organiser <folder>\n";
        return 1;
    }

    fs::path root = argv[1];
    std::error_code ec;
    Plan plan = planOrganise(root, ec);

    if (ec) {
        std::cerr << "Couldn't open " << root << ": " << ec.message() << "\n";
        return 1;
    }

    if (plan.moves.empty()) {
        std::cout << "Nothing to organise.\n";
        return 0;
    }

    for (const Move &move : plan.moves) {
        std::cout << move.from.filename() << " -> " << move.to << "\n";
    }

    if (argc >= 3 && std::string(argv[2]) == "--view-only") {
        return 0;
    }

    ApplyResult result = applyPlan(plan);

    for (const Failure &failure : result.failures) {
        std::cerr << "Couldn't move " << failure.move.from.filename() << ": " << failure.error.message() << "\n";
    }

    std::cout << "Moved " << result.moved << " of " << plan.moves.size() << " files.\n";
    return result.failures.empty() ? 0 : 1;
}
