#ifndef FINGERPRINT_GENERATOR_H
#define FINGERPRINT_GENERATOR_H

#include <string>
#include <unordered_map>
#include <vector>

#include "Token.h"

using Hash = long long;

class FingerprintGenerator
{
private:

    std::unordered_map<std::string, int> tokenToId;

    int nextId = 1;

    std::vector<int> encodeTokens(
        const std::vector<Token>& tokens);

public:

    std::vector<Hash> generateFingerprints(
        const std::vector<Token>& tokens,
        int k = 5);

    std::vector<Hash> selectFingerprints(
        const std::vector<Hash>& hashes,
        int window = 4);
};

#endif