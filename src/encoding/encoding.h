#pragma once

#include "config.h"
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

// Byte-level BPE (for QWEN 3 and several other modern models)
class Tokenizer {
  public:
    Tokenizer(std::unordered_map<uint64_t, MergeRule>&& merges, Config::ModelConfig&& config);

    std::vector<int> encode(std::string_view text) const;
    std::optional<std::string> decode(int prev_token, int token) const;

  private:
    // The 2 tables for vocabulary look-up
    const std::vector<std::string> id_to_string;
    const std::array<int, 256> byte_to_id;
    const std::unordered_map<std::string, int> special_tokens_id;
    // Merges list (read from merges.txt)
    const std::unordered_map<uint64_t, MergeRule> merges;
    const Config::ModelConfig config;

  private:
    // Encode regular text stripped of strings in `special_tokens_id`.
    std::vector<int> encode_regular(std::string_view regular_text) const;
    // Divide a slice of regular text.
    std::vector<std::string_view> pre_tokenize(std::string_view regular_text) const;
    // Tokenize pieces produced by pre-tokenization, with merge rules applied.
    std::vector<int> piece_ids(std::string_view piece) const;
};

// Note: Currently not used - this was an accidental implementation when I referenced the llama2.c
// code and did not look up whether it can be used for QWEN 3.
class SentencePieceTokenizer {
  public:
    SentencePieceTokenizer(std::vector<float>&& vocab_scores, Config::ModelConfig&& config);

    std::vector<int> encode(std::string_view text, bool string_begin, bool string_end) const;
    std::optional<std::string> decode(int prev_token, int token) const;

  private:
    // The 2 tables for vocabulary look-up
    const std::vector<std::string> id_to_string;
    const std::unordered_map<std::string, int> string_to_id;
    // For deciding on merge pair
    const std::vector<float> vocab_scores;
    const Config::ModelConfig config;
};
