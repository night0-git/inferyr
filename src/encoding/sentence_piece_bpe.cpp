#include "encoding/encoding.h"
#include <limits>

std::vector<int> SentencePieceTokenizer::encode(std::string_view text, bool string_begin,
                                                bool string_end) const {
    if (text.empty()) {
        return std::vector<int>();
    }

    std::vector<int> tokens;
    tokens.reserve(text.size() + 3);

    // BOS (1)
    if (string_begin) {
        tokens.push_back(1);
    }

    // UTF-8 layout
    // First code point	Last code point	Byte 1      Byte 2      Byte 3      Byte 4
    // U+0000	        U+007F	        0xxxxxxx
    // U+0080	        U+07FF	        110xxxxx	10xxxxxx
    // U+0800	        U+FFFF	        1110xxxx	10xxxxxx	10xxxxxx
    // U+10000	        U+10FFFF        11110xxx	10xxxxxx	10xxxxxx	10xxxxxx
    std::string buffer = "";
    for (unsigned char c : text) {
        // If the first 2 bits are 10, it is a continuation byte, append.
        if ((c & 0xC0) == 0x80) {
            buffer += c;
            continue;
        }

        // Token is complete, process it.

        if (auto it = string_to_id.find(buffer); it != string_to_id.end()) {
            // Found in table.
            tokens.push_back(it->second);
        } else {
            // Fallback: encode each byte as a token
            for (char c : buffer) {
                if (auto it = string_to_id.find(std::string{c}); it != string_to_id.end()) {
                    tokens.push_back(it->second);
                }
            }
        }

        // Reset the buffer and start reading a new token.
        buffer.clear();
        buffer += c;
    }

    // Iteratively merge the highest-scoring pair.
    std::string merged;
    while (tokens.size() >= 2) {
        float best_score = -std::numeric_limits<float>::infinity();
        int best_id = -1;
        size_t best_idx = 0;

        for (size_t i = 0; i + 1 < tokens.size(); ++i) {
            merged.clear();
            merged += id_to_string[tokens[i]];
            merged += id_to_string[tokens[i + 1]];

            if (auto it = string_to_id.find(merged); it != string_to_id.end()) {
                int id = it->second;
                if (vocab_scores[id] > best_score) {
                    best_score = vocab_scores[id];
                    best_id = id;
                    best_idx = i;
                }
            }
        }

        if (best_id == -1) {
            break;
        }

        tokens[best_idx] = best_id;
        tokens.erase(tokens.begin() + static_cast<std::ptrdiff_t>(best_idx + 1));
    }

    // EOS (2)
    if (string_end) {
        tokens.push_back(2);
    }

    return tokens;
}

std::optional<std::string> SentencePieceTokenizer::decode(int prev_token, int token) const {
    if (token < 0 || static_cast<size_t>(token) >= id_to_string.size()) {
        return std::nullopt;
    }
    return id_to_string[token];
}
