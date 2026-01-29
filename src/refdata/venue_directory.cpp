#include "aurora/refdata/venue_directory.hpp"

#include <algorithm>
#include <utility>

namespace aurora::refdata {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

VenueDirectory::VenueDirectory(std::string label) : label_(std::move(label)) {}

VenueDirectory::~VenueDirectory() = default;

std::optional<Venue> VenueDirectory::find(const std::string& key) {
    const auto it = instruments_.find(key);
    if (it == instruments_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string VenueDirectory::register_venue(const std::string& name, Venue entry) {
    auto [it, inserted] = instruments_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

std::size_t VenueDirectory::count() {
    return instruments_.size();
}

}  // namespace aurora::refdata
