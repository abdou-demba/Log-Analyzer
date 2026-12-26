#ifndef LOGANALYZER_H
#define LOGANALYZER_H
#include "AuthenticationLog.h"
#include <vector>
#include <string>

class LogAnalyzer{
    private:
        std::vector<AuthenticationLog> logs;
        int failedThreshold;

    public:
        LogAnalyzer();
        bool loadFromFile(const std::string& filename);
        void displayAllLogs() const;

        void displayStatistics() const;
        void detectSuspiciousIPs() const;
        void exportReport(const std::string& filename) const;
};  


#endif