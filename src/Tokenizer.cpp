#include "Tokenizer.h"

#include <unordered_set>
#include <cctype>

namespace
{
    const std::unordered_set<std::string> keywords =
    {
        "int","float","double","char","bool","void","short","long",
        "unsigned","signed","wchar_t","size_t","auto",
        "if","else","for","while","do","switch","case","default",
        "break","continue","return","goto",
        "class","struct","union","enum","public","private","protected",
        "friend","virtual","override","final","explicit","this",
        "using","namespace","const","constexpr","mutable","volatile",
        "static","inline","extern","register","typedef","typename",
        "template","sizeof","new","delete","try","catch","throw",
        "noexcept","operator","decltype","nullptr","true","false",
        "static_cast","dynamic_cast","const_cast","reinterpret_cast"
    };

    bool isKeyword(const std::string& word)
    {
        return keywords.count(word) != 0;
    }

    const std::unordered_set<std::string> operators3 =
    {
        "<<=", ">>=", "..."
    };

    const std::unordered_set<std::string> operators2 =
    {
        "==","!=","<=",">=","&&","||","<<",">>",
        "++","--","+=","-=","*=","/=","%=","&=","|=","^=",
        "->","::"
    };

    const std::unordered_set<char> operators1 =
    {
        '+','-','*','/','%','=','<','>','!','&','|','^','~','?',':','.'
    };

    const std::unordered_set<char> delimiters =
    {
        '(',')','{','}','[',']',';',','
    };

    bool isDelimiter(char c)
    {
        return delimiters.count(c) != 0;
    }
}

std::vector<Token> Tokenizer::tokenize(const std::string& code)
{
    std::vector<Token> tokens;

    int n = static_cast<int>(code.size());
    int i = 0;

    while(i < n)
    {
        if(std::isspace(static_cast<unsigned char>(code[i])))
        {
            i++;
            continue;
        }
        if(code[i] == '#')
        {
            while(i < n && code[i] != '\n')
            {
                if(code[i] == '\\' && i + 1 < n && code[i+1] == '\n')
                {
                    i += 2;
                    continue;
                }
                i++;
            }
            continue;
        }

        if(code[i] == '/' && i + 1 < n && code[i+1] == '/')
        {
            i += 2;
            while(i < n && code[i] != '\n') i++;
            continue;
        }

        if(code[i] == '/' && i + 1 < n && code[i+1] == '*')
        {
            i += 2;
            while(i + 1 < n && !(code[i] == '*' && code[i+1] == '/')) i++;
            i = std::min(i + 2, n);
            continue;
        }

        if(code[i] == '"')
        {
            std::string str;
            str += code[i++];

            while(i < n && code[i] != '"' && code[i] != '\n')
            {
                if(code[i] == '\\' && i + 1 < n)
                {
                    str += code[i++];
                    str += code[i++];
                }
                else
                {
                    str += code[i++];
                }
            }

            if(i < n && code[i] == '"')
            {
                str += code[i++];
            }

            tokens.emplace_back(TokenType::StringLiteral, str);
            continue;
        }

        if(code[i] == '\'')
        {
            std::string ch;
            ch += code[i++];

            while(i < n && code[i] != '\'' && code[i] != '\n')
            {
                if(code[i] == '\\' && i + 1 < n)
                {
                    ch += code[i++];
                    ch += code[i++];
                }
                else
                {
                    ch += code[i++];
                }
            }

            if(i < n && code[i] == '\'')
            {
                ch += code[i++];
            }

            tokens.emplace_back(TokenType::CharacterLiteral, ch);
            continue;
        }

        if(std::isalpha(static_cast<unsigned char>(code[i])) || code[i] == '_')
        {
            std::string word;

            while(i < n && (std::isalnum(static_cast<unsigned char>(code[i])) || code[i] == '_'))
            {
                word += code[i];
                i++;
            }

            if(isKeyword(word))
                tokens.emplace_back(TokenType::Keyword, word);
            else
                tokens.emplace_back(TokenType::Identifier, word);

            continue;
        }

        if(std::isdigit(static_cast<unsigned char>(code[i])) ||
           (code[i] == '.' && i + 1 < n && std::isdigit(static_cast<unsigned char>(code[i+1]))))
        {
            std::string number;

            if(code[i] == '0' && i + 1 < n && (code[i+1] == 'x' || code[i+1] == 'X'))
            {
                number += code[i++];
                number += code[i++];

                while(i < n && std::isxdigit(static_cast<unsigned char>(code[i])))
                {
                    number += code[i++];
                }
            }
            else
            {
                while(i < n && std::isdigit(static_cast<unsigned char>(code[i])))
                {
                    number += code[i++];
                }

                if(i < n && code[i] == '.')
                {
                    number += code[i++];

                    while(i < n && std::isdigit(static_cast<unsigned char>(code[i])))
                    {
                        number += code[i++];
                    }
                }

                if(i < n && (code[i] == 'e' || code[i] == 'E'))
                {
                    int save = i;
                    std::string exponent;
                    exponent += code[i++];

                    if(i < n && (code[i] == '+' || code[i] == '-'))
                    {
                        exponent += code[i++];
                    }

                    if(i < n && std::isdigit(static_cast<unsigned char>(code[i])))
                    {
                        while(i < n && std::isdigit(static_cast<unsigned char>(code[i])))
                        {
                            exponent += code[i++];
                        }
                        number += exponent;
                    }
                    else
                    {
                        i = save;
                    }
                }
            }

            while(i < n && (code[i] == 'u' || code[i] == 'U' ||
                            code[i] == 'l' || code[i] == 'L' ||
                            code[i] == 'f' || code[i] == 'F'))
            {
                number += code[i++];
            }

            tokens.emplace_back(TokenType::Number, number);
            continue;
        }

        if(i + 2 < n)
        {
            std::string threeChar = code.substr(i, 3);

            if(operators3.count(threeChar))
            {
                tokens.emplace_back(TokenType::Operator, threeChar);
                i += 3;
                continue;
            }
        }

        if(i + 1 < n)
        {
            std::string twoChar = code.substr(i, 2);

            if(operators2.count(twoChar))
            {
                tokens.emplace_back(TokenType::Operator, twoChar);
                i += 2;
                continue;
            }
        }

        if(operators1.count(code[i]))
        {
            tokens.emplace_back(TokenType::Operator, std::string(1, code[i]));
            i++;
            continue;
        }

        if(isDelimiter(code[i]))
        {
            tokens.emplace_back(TokenType::Delimiter, std::string(1, code[i]));
            i++;
            continue;
        }

        i++;
    }

    return tokens;
}
