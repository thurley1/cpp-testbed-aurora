#ifndef AURORA_CORE_CONFIG_LOADER_HPP
#define AURORA_CORE_CONFIG_LOADER_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aurora::core {

/// Cross-cutting primitives: clock, config, logging, pooling, results.
class ConfigLoader {
public:
    explicit ConfigLoader(std::string label);
    ~ConfigLoader();

    Config load_file(const std::filesystem::path& path);
    Config load_env(std::string_view prefix);

private:
    std::string label_;
    std::map<std::string, std::string> registry_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::core

#endif  // AURORA_CORE_CONFIG_LOADER_HPP
