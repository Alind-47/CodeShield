#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H

#include "AnalysisReport.h"

class ReportGenerator
{
public:

    void printReport(
        const AnalysisReport& report,
        const char* file1,
        const char* file2);
};

#endif