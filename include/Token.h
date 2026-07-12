#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <utility>

enum class TokenType
{
    Keyword,
    Identifier,
    Number,
    Operator,
    Delimiter,
    StringLiteral,
    CharacterLiteral,
    Unknown
};

struct Token
{
    TokenType type;
    std::string value;

    Token() = default;

    Token(TokenType type, std::string value)
        : type(type),
          value(std::move(value))
    {
        
    }
};

#endif