#include "ReportGenerator.h"

#include <iomanip>
#include <iostream>

namespace
{
    std::string confidenceFor(double score)
    {
        if(score >= 80.0) return "HIGH";
        if(score >= 50.0) return "MEDIUM";
        return "LOW";
    }

    std::string verdictFor(double score)
    {
        if(score >= 80.0) return "Highly Similar";
        if(score >= 50.0) return "Moderately Similar";
        return "Low Similarity";
    }
}

void ReportGenerator::printReport(
        const AnalysisReport& report,
        const char* file1,
        const char* file2)
{
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n";
    std::cout << "                 CodeShield v1.1\n\n";

    std::cout << "Input Files\n\n";

    std::cout << "File 1 : " << file1 << '\n';
    std::cout << "File 2 : " << file2 << "\n\n";

    std::cout << "Analysis Statistics\n\n";

    std::cout << "Tokens\n";
    std::cout << "  File 1 : " << report.tokensFile1 << '\n';
    std::cout << "  File 2 : " << report.tokensFile2 << "\n\n";

    std::cout << "Representative Fingerprints\n";
    std::cout << "  File 1 : " << report.winnowedFingerprintsFile1 << '\n';
    std::cout << "  File 2 : " << report.winnowedFingerprintsFile2 << "\n\n";

    std::cout << "Similarity Results\n\n";

    std::cout << "Primary Similarity (Winnowed)\n";
    std::cout << "  Jaccard Similarity : "
              << report.winnowed.jaccardScore << "%\n";
    std::cout << "  Containment        : "
              << report.winnowed.containmentScore << "%\n\n";

    std::cout << "Secondary Similarity (Raw k-grams)\n";
    std::cout << "  Jaccard Similarity : "
              << report.raw.jaccardScore << "%\n";
    std::cout << "  Containment        : "
              << report.raw.containmentScore << "%\n\n";

    double score = report.winnowed.jaccardScore;

    std::cout << "Confidence : "
              << confidenceFor(score) << '\n';

    std::cout << "Verdict    : "
              << verdictFor(score) << "\n";
}