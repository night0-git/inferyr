#include "config.h"

namespace Config {
ModelConfig ModelConfig::load(std::string_view path) {}

std::unordered_map<uint64_t, MergeRule> Merges::load(std::string_view path) {}
} // namespace Config
