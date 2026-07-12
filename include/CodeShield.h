#ifndef CODESHIELD_H
#define CODESHIELD_H

#include "FileReader.h"
#include "Tokenizer.h"
#include "Normalizer.h"
#include "FingerprintGenerator.h"
#include "SimilarityEngine.h"
#include "ReportGenerator.h"

class CodeShield
{
private:

    FileReader reader;

    Tokenizer tokenizer;

    Normalizer normalizer;

    FingerprintGenerator generator;

    SimilarityEngine similarity;

    ReportGenerator report;

public:

    int run(int argc,char* argv[]);
};

#endif