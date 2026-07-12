#include "SimilarityEngine.h"

#include <unordered_set>
#include <algorithm>

SimilarityResult SimilarityEngine::compare(
        const std::vector<long long>& first,
        const std::vector<long long>& second)
{
    std::unordered_set<long long> setA(
        first.begin(),
        first.end());

    std::unordered_set<long long> setB(
        second.begin(),
        second.end());

    int matched = 0;

    const auto& smaller = setA.size() <= setB.size() ? setA : setB;
    const auto& larger  = setA.size() <= setB.size() ? setB : setA;

    for(auto hash : smaller)
    {
        if(larger.count(hash))
            matched++;
    }

    int unionSize =
        static_cast<int>(setA.size()) +
        static_cast<int>(setB.size()) -
        matched;

    int smallerSize = static_cast<int>(std::min(setA.size(), setB.size()));

    SimilarityResult result;

    result.matchedFingerprints = matched;
    result.totalFingerprintsFile1 = static_cast<int>(setA.size());
    result.totalFingerprintsFile2 = static_cast<int>(setB.size());
    result.unionFingerprints = unionSize;

    result.jaccardScore = (unionSize == 0)
        ? 100.0
        : 100.0 * matched / unionSize;

    if(smallerSize == 0)
        result.containmentScore = (larger.empty()) ? 100.0 : 0.0;
    else
        result.containmentScore = 100.0 * matched / smallerSize;

    return result;
}
