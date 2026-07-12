#ifndef ANALYSIS_REPORT_H
#define ANALYSIS_REPORT_H

#include "SimilarityResult.h"

struct AnalysisReport
{
    SimilarityResult winnowed;
    SimilarityResult raw;

    int tokensFile1 = 0;
    int tokensFile2 = 0;

    int normalizedTokensFile1 = 0;
    int normalizedTokensFile2 = 0;

    int rollingHashesFile1 = 0;
    int rollingHashesFile2 = 0;

    int winnowedFingerprintsFile1 = 0;
    int winnowedFingerprintsFile2 = 0;

    int kGramSize = 0;
    int winnowWindow = 0;
};

#endif