#pragma once

#include <cstdint>
#include <string_view>
#include <unordered_map>

// QWEN 3 0.6B (GPT, Llama too) uses merge rules instead of vocab score.
struct MergeRule {
    int rank;     // row index in merges list (0 = highest priority)
    int merge_id; // vocab id of left + right
};

namespace Config {

struct ModelConfig {
    int vocab_size;
    int hidden_size;
    int intermediate_size;
    int num_hidden_layers;
    int num_attention_heads;
    int num_key_value_heads;
    int head_dim;
    int max_position_embeddings;
    float rms_norm_eps;
    float rope_theta;
    int bos_token_id;
    int eos_token_id;
    bool tie_word_embeddings;
    bool attention_bias = false;

    static ModelConfig load(std::string_view path);
};

namespace Merges {

std::unordered_map<uint64_t, MergeRule> load(std::string_view path);

} // namespace Merges

} // namespace Config
