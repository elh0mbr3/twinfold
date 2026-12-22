#include "twinfold/organise.hpp"

#include <algorithm>
#include <cctype>
#include <map>

namespace twinfold {

    namespace {
        const std::map<std::string, std::string> categories = {
            {".pdf", "Documents"}, {".jpg", "Images"},
            {".png", "Images"}, {".txt", "Documents"},
            {".mp3", "Music"}, {".mp4", "Videos"},
            {".cpp", "Code"}, {".zip", "Archives"}
        };
    }

    std::string categoryFor(const fs::path &file) {
        std::string ext = file.extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return std::tolower(c); });
        auto it = categories.find(ext);
        return it != categories.end() ? it->second : "Other";
    }

    fs::path uniqueDestination(const fs::path &folder, const fs::path &file) {
        fs::path dest = folder / file.filename();
        for (int n = 1; fs::exists(dest); n++) {
            dest = folder / (file.stem().string() + " (" + std::to_string(n) + ")" + file.extension().string());
        }
        return dest;
    }

    bool moveFile(const fs::path &from, const fs::path &to, std::error_code &ec) {
        fs::rename(from, to, ec);

        if (ec == std::errc::cross_device_link) {
            ec.clear();
            fs::copy_file(from, to, fs::copy_options::none, ec);
            if (ec) {
                return false;
            }
            fs::remove(from, ec);
        }

        return !ec;
    }

    bool isHidden(const fs::path &file) {
        std::string name = file.filename().string();
        return !name.empty() && name[0] == '.';
    }

    Plan planOrganise(const fs::path &root, std::error_code &ec) {
        Plan plan;
        plan.root = root;

        fs::directory_iterator folder(root, ec);

        if (ec) {
            return plan;
        }

        for (const auto &entry : folder) {
            if (entry.is_regular_file() && !isHidden(entry.path())) {
                fs::path target = root / categoryFor(entry.path());
                fs::path destination = uniqueDestination(target, entry.path());
                plan.moves.push_back({entry.path(), destination});
            }
        }

        return plan;
    }

    ApplyResult applyPlan(const Plan &plan) {
        ApplyResult result;

        for (const Move &move : plan.moves) {
            std::error_code ec;

            if (fs::exists(move.to, ec)) {
                ec = std::make_error_code(std::errc::file_exists);
            }
            if (!ec) {
                fs::create_directories(move.to.parent_path(), ec);
            }
            if (!ec) {
                moveFile(move.from, move.to, ec);
            }

            if (ec) {
                result.failures.push_back({move, ec});
            } else {
                result.moved++;
            }
        }

        return result;
    }
}