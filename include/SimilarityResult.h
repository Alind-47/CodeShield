#ifndef SIMILARITY_RESULT_H
#define SIMILARITY_RESULT_H

struct SimilarityResult
{
    double jaccardScore = 0.0;
    double containmentScore = 0.0;

    int matchedFingerprints = 0;
    int totalFingerprintsFile1 = 0;
    int totalFingerprintsFile2 = 0;
    int unionFingerprints = 0;
};

#endif