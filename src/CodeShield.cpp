#include "CodeShield.h"

#include <iostream>
#include <cstdlib>
#include <algorithm>

int CodeShield::run(int argc, char* argv[])
{
    if(argc != 3 && argc != 5)
    {
        std::cout << "Usage:\n\n";
        std::cout << "CodeShield.exe <file1> <file2>\n";
        std::cout << "CodeShield.exe <file1> <file2> <k-gram size> <winnow window>\n";
        return 1;
    }

    int k = 5;
    int window = 4;

    if(argc == 5)
    {
        k = std::atoi(argv[3]);
        window = std::atoi(argv[4]);

        if(k < 1 || window < 1)
        {
            std::cout << "Error: k-gram size and winnow window must both be >= 1\n";
            return 1;
        }
    }

    try
    {
        AnalysisReport analysis;

        std::string code1 = reader.readFile(argv[1]);
        std::string code2 = reader.readFile(argv[2]);

        auto tokens1 = tokenizer.tokenize(code1);
        auto tokens2 = tokenizer.tokenize(code2);

        auto normalized1 = normalizer.normalize(tokens1);
        auto normalized2 = normalizer.normalize(tokens2);

       
        auto hashes1 = generator.generateFingerprints(normalized1, k);
        auto hashes2 = generator.generateFingerprints(normalized2, k);

        auto winnowed1 = generator.selectFingerprints(hashes1, window);
        auto winnowed2 = generator.selectFingerprints(hashes2, window);

        analysis.winnowed = similarity.compare(winnowed1, winnowed2);
        analysis.raw = similarity.compare(hashes1, hashes2);

        analysis.tokensFile1 = static_cast<int>(tokens1.size());
        analysis.tokensFile2 = static_cast<int>(tokens2.size());

        analysis.normalizedTokensFile1 = static_cast<int>(normalized1.size());
        analysis.normalizedTokensFile2 = static_cast<int>(normalized2.size());

        analysis.rollingHashesFile1 = static_cast<int>(hashes1.size());
        analysis.rollingHashesFile2 = static_cast<int>(hashes2.size());

        analysis.winnowedFingerprintsFile1 = static_cast<int>(winnowed1.size());
        analysis.winnowedFingerprintsFile2 = static_cast<int>(winnowed2.size());

        analysis.kGramSize = k;
        analysis.winnowWindow = window;

        report.printReport(analysis, argv[1], argv[2]);
    }
    catch(const std::exception& e)
    {
        std::cout << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
