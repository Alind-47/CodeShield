#ifndef NORMALIZER_H
#define NORMALIZER_H

#include <vector>

#include "Token.h"

class Normalizer
{
public:

    std::vector<Token> normalize(const std::vector<Token>& tokens);

};

#endif