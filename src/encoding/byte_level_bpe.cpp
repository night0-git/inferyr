#include "encoding.h"

namespace {

uint64_t pack_pair(int left, int right) {
    auto hi = static_cast<uint64_t>(left) << 32;
    auto lo = static_cast<uint64_t>(right);
    return hi | lo;
}

void append_tokens(std::vector<int>& tokens, std::vector<int>&& new_tokens) {
    tokens.insert(tokens.end(), new_tokens.begin(), new_tokens.end());
}

} // namespace

std::vector<int> Tokenizer::piece_ids(std::string_view piece) const {
    std::vector<int> ids;
    for (unsigned char b : piece) {
        ids.push_back(byte_to_id[b]);
    }

    // Iteratively merge pairs.
    while (ids.size() >= 2) {
        int best_rank = std::numeric_limits<int>::max();
        int best_left = -1;
        int best_right = -1;
        int best_merged = -1;

        for (int i = 0; i < ids.size() - 1; i++) {
            int left = ids[i];
            int right = ids[i + 1];
            auto it = merges.find(pack_pair(left, right));
            if (it != merges.end() && it->second.rank > best_rank) {
                best_rank = it->second.rank;
                best_left = ids[left];
                best_right = ids[right];
                best_merged = it->second.merge_id;
            }
        }

        if (best_merged == -1) {
            break;
        }

        // Rewrite the ids vector from left to right, packing all occurences of left-right into
        // pair.
        int write = 0;
        for (int read = 0; read < ids.size();) {
            if (read < ids.size() - 1 && ids[read] == best_left && ids[read + 1] == best_right) {
                ids[write++] = best_merged;
                read += 2;
            } else {
                ids[write++] = ids[read++];
            }
        }
        // Trim off the padding caused by packing.
        ids.resize(write);
    }

    return ids;
}

std::vector<std::string_view> Tokenizer::pre_tokenize(std::string_view regular_text) const {
    // TODO: Separate into pieces using custom regex
}

std::vector<int> Tokenizer::encode_regular(std::string_view regular_text) const {
    std::vector<int> tokens;
    std::vector<std::string_view> pieces = pre_tokenize(regular_text);
    for (auto p : pieces) {
        append_tokens(tokens, piece_ids(p));
    }
    return tokens;
}

std::vector<int> Tokenizer::encode(std::string_view text) const {
    if (text.empty()) {
        return std::vector<int>();
    }

    std::vector<int> tokens;
    tokens.reserve(text.size() + 3);

    size_t cursor = 0;
    while (cursor != std::string::npos) {
        size_t best_pos = std::string::npos;
        size_t best_len = 0;
        int best_id = -1;
        // There are only a few special tokens (~26 for QWEN 3) so we just scan them over and find
        // the earliest (tie-break by length).
        for (auto& [tok, id] : special_tokens_id) {
            size_t pos = text.find(tok);
            if (pos == std::string::npos) {
                continue;
            }

            if (pos < best_pos || (pos == best_pos && tok.size() > best_len)) {
                best_pos = pos;
                best_len = tok.size();
                best_id = id;
            }
        }

        // No more special piece, encode the rest.
        if (best_id == -1) {
            append_tokens(tokens, encode_regular(text.substr(cursor)));
            break;
        }

        // Consume the regular text.
        if (best_pos > cursor) {
            append_tokens(tokens, encode_regular(text.substr(cursor, best_pos - cursor)));
        }

        // Consume the special piece.
        tokens.push_back(best_id);
        cursor = best_pos + best_len;
    }

    return tokens;
}

std::optional<std::string> Tokenizer::decode(int prev_token, int token) const {
    if (token < 0 || static_cast<size_t>(token) >= id_to_string.size()) {
        return std::nullopt;
    }
    return id_to_string[token];
}
