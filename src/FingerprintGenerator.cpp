#include "FingerprintGenerator.h"

#include <string>

using ll = long long;

namespace
{
    const ll MOD = 1000000007LL;
    const ll BASE = 911382323LL;
}

std::vector<int> FingerprintGenerator::encodeTokens(
        const std::vector<Token>& tokens)
{
    std::vector<int> encoded;

    for(const auto& token : tokens)
    {
        std::string key =
            std::to_string(static_cast<int>(token.type))
            + "#"
            + token.value;

        if(!tokenToId.count(key))
        {
            tokenToId[key] = nextId++;
        }

        encoded.push_back(tokenToId[key]);
    }

    return encoded;
}

std::vector<long long> FingerprintGenerator::generateFingerprints(
        const std::vector<Token>& tokens,
        int k)
{
    std::vector<int> values = encodeTokens(tokens);

    std::vector<long long> fingerprints;

    int n = values.size();

    if(n < k)
        return fingerprints;

    long long highestPower = 1;

    for(int i = 1; i < k; i++)
    {
        highestPower =
            (highestPower * BASE) % MOD;
    }

    long long hash = 0;

    for(int i = 0; i < k; i++)
    {
        hash =
            (hash * BASE + values[i]) % MOD;
    }

    fingerprints.push_back(hash);

    for(int i = k; i < n; i++)
    {
        hash =
            (hash -
             values[i-k] * highestPower % MOD
             + MOD) % MOD;

        hash =
            (hash * BASE + values[i]) % MOD;

        fingerprints.push_back(hash);
    }

    return fingerprints;
}

std::vector<long long> FingerprintGenerator::selectFingerprints(
        const std::vector<long long>& hashes,
        int window)
{
    std::vector<long long> selected;

    int n = hashes.size();

    if(n == 0)
        return selected;

    if(n <= window)
    {
        long long minimum = hashes[0];

        for(int i = 1; i < n; i++)
        {
            minimum = std::min(minimum, hashes[i]);
        }

        selected.push_back(minimum);

        return selected;
    }

    long long lastSelected = -1;

    for(int i = 0; i + window <= n; i++)
    {
        long long minimum = hashes[i];

        for(int j = i; j < i + window; j++)
        {
            minimum = std::min(minimum, hashes[j]);
        }

        if(selected.empty() || minimum != lastSelected)
        {
            selected.push_back(minimum);
            lastSelected = minimum;
        }
    }

    return selected;
}