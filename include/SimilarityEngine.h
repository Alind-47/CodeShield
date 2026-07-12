#ifndef SIMILARITY_ENGINE_H
#define SIMILARITY_ENGINE_H
#include "SimilarityResult.h"

#include <vector>

class SimilarityEngine
{
public:

    SimilarityResult compare(const std::vector<long long>& first, const std::vector<long long>& second);

};

#endif
