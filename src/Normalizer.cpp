#include "Normalizer.h"

#include <unordered_set>

namespace
{
    const std::unordered_set<std::string> reserved =
    {
        "main", "std",

        "cin", "cout", "cerr", "clog", "endl", "flush", "getline",

        "vector", "pair", "map", "set", "string", "array", "tuple",
        "unordered_map", "unordered_set", "multiset", "multimap",
        "queue", "priority_queue", "stack", "deque", "list",
        "forward_list", "bitset",

        "sort", "reverse", "unique", "swap", "accumulate",
        "count", "count_if", "find", "find_if",
        "lower_bound", "upper_bound", "binary_search",
        "next_permutation", "prev_permutation",
        "distance", "fill", "merge", "partition", "nth_element",

        "min", "max", "abs", "pow", "sqrt",
        "ceil", "floor", "round",
        "gcd", "lcm",
        "greater", "less",

        "first", "second",
        "size", "begin", "end",
        "rbegin", "rend",

        "push_back", "pop_back",
        "push_front", "pop_front",
        "emplace", "emplace_back",
        "insert", "erase",
        "clear", "empty",

        "top", "front", "back",
        "at", "data",
        "length", "substr", "c_str"
    };
}

std::vector<Token> Normalizer::normalize(
        const std::vector<Token>& tokens)
{
    std::vector<Token> normalized;
    normalized.reserve(tokens.size());

    for(const auto& token : tokens)
    {
        if(token.type == TokenType::Identifier)
        {
            if(reserved.count(token.value))
            {
                normalized.push_back(token);
            }
            else
            {
                normalized.emplace_back(
                    TokenType::Identifier,
                    "ID");
            }

            continue;
        }

        if(token.type == TokenType::Number)
        {
            normalized.emplace_back(
                TokenType::Number,
                "NUM");

            continue;
        }

        if(token.type == TokenType::StringLiteral)
        {
            normalized.emplace_back(
                TokenType::StringLiteral,
                "STR");

            continue;
        }

        if(token.type == TokenType::CharacterLiteral)
        {
            normalized.emplace_back(
                TokenType::CharacterLiteral,
                "CHR");

            continue;
        }

        normalized.push_back(token);
    }

    return normalized;
}