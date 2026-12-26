#include "LogAnalyzer.h"
#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <string>
#include <map>

LogAnalyzer::LogAnalyzer(){
    failedThreshold = 3;
}

bool LogAnalyzer::loadFromFile(const std::string& filename){
    std::ifstream file;
    file.open(filename);
    

    std::string line;

    if(!file.is_open()){
        std::cout << "Error opening " << filename << std::endl;
        return false;
        
    }

    logs.clear();

    while(std::getline(file, line)){
        std::string timestamp, username, ipAddress, status;
        std::stringstream segment(line);
        
        std::getline(segment, timestamp, ',');
        std::getline(segment, username, ',');
        std::getline(segment, ipAddress, ',');
        std::getline(segment, status);
        
        
        if (!timestamp.empty() && !username.empty() && !ipAddress.empty() && !status.empty()) {
            logs.push_back(AuthenticationLog(timestamp, username, ipAddress, status));
        }
    }
    
    file.close();
    return true;

}

void LogAnalyzer::displayAllLogs() const {
    if (logs.empty()) {
        std::cout << "Logs Empty" << std::endl;
        return;
    }

    std::cout << "\nTotal Records: " << logs.size() << "\n\n";
    std::cout << std::left
              << std::setw(22) << "Timestamp"
              << std::setw(16) << "Username"
              << std::setw(17) << "IP Address"
              << "Status" << std::endl;
    std::cout << std::string(65, '-') << std::endl;

    for (const auto& log : logs) {
        log.display();
    }
}

void LogAnalyzer::displayStatistics() const {
    if (logs.empty()) {
        std::cout << "Logs Empty" << std::endl;
        return;
    }

    int successCount = 0;
    int failedCount = 0;

    for (const auto& log : logs) {
        if(log.getStatus() == "SUCCESS"){
            successCount += 1;
        }
        if(log.getStatus() == "FAILED"){
            failedCount += 1;
        }
    }

    double failureRate = (static_cast<double>(failedCount) / logs.size()) * 100.0;

    std::cout << "\n=== Login Statistics ===\n"
          << "Total Attempts: " << logs.size() << "\n"
          << "Successful:     " << successCount << "\n"
          << "Failed:         " << failedCount << "\n"
          << "Failure Rate:   " << std::fixed << std::setprecision(2)
          << failureRate << "%" << std::endl;
}

void LogAnalyzer::detectSuspiciousIPs() const{
    if (logs.empty()) {
        std::cout << "Logs Empty" << std::endl;
        return;
    }

    std::map<std::string , int> failedIPs;

    for (const auto& log : logs) {
        if(log.getStatus() == "FAILED"){
            failedIPs[log.getIpAddress()]++;
        }
    }

    bool foundSuspicious = false;

    for (const auto& entry : failedIPs) {
        if (entry.second >= failedThreshold) {
            std::cout << "Suspicious IP: " << entry.first
                      << " (" << entry.second << " failed attempts)" << std::endl;
            foundSuspicious = true;
        }
    }

    if (!foundSuspicious) {
        std::cout << "No suspicious IPs detected." << std::endl;
    }
}

void LogAnalyzer::exportReport(const std::string& filename) const{
    if (logs.empty()) {
        std::cout << "Logs Empty" << std::endl;
        return;
    }

    std::ofstream outFile(filename);

    if(!outFile.is_open()){
        std::cout << "Error Exporting to " << filename << std::endl;
        return;  
    }

    int successCount = 0;
    int failedCount = 0;

    for (const auto& log : logs) {
        if(log.getStatus() == "SUCCESS"){
            successCount += 1;
        }
        if(log.getStatus() == "FAILED"){
            failedCount += 1;
        }
    }

    double failureRate = (static_cast<double>(failedCount) / logs.size()) * 100.0;

    outFile << "\n=== Login Statistics ===\n"
          << "Total Attempts: " << logs.size() << "\n"
          << "Successful:     " << successCount << "\n"
          << "Failed:         " << failedCount << "\n"
          << "Failure Rate:   " << std::fixed << std::setprecision(2)
          << failureRate << "%" << std::endl;

    std::map<std::string , int> failedIPs;

    for (const auto& log : logs) {
        if(log.getStatus() == "FAILED"){
            failedIPs[log.getIpAddress()]++;
        }
    }

    bool foundSuspicious = false;

    outFile << "\n=== Suspicious IPs ===\n";

    for (const auto& entry : failedIPs) {
        if (entry.second >= failedThreshold) {
            outFile << "Suspicious IP: " << entry.first
                      << " (" << entry.second << " failed attempts)" << std::endl;
            foundSuspicious = true;
        }
    }

    if (!foundSuspicious) {
        outFile << "No suspicious IPs detected." << std::endl;
    }

    outFile.close();


    std::cout << "Successfully Exported Statistics to " << filename << std::endl;

}
