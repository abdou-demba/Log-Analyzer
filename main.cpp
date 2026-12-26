#include "LogAnalyzer.h"
#include <iostream>
#include <string>

int main() {
    LogAnalyzer analyzer;
    int choice = 0;
    std::string filename;
    std::string outputFile;

    while (choice != 6) {
        std::cout << "\n=== Authentication Log Analyzer ===\n"
                  << "1. Load log file\n"
                  << "2. Display all logs\n"
                  << "3. View statistics\n"
                  << "4. Detect suspicious IPs\n"
                  << "5. Export report\n"
                  << "6. Exit\n"
                  << "Enter choice: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
            case 1:
                std::cout << "Enter filename: ";
                std::getline(std::cin, filename);
                analyzer.loadFromFile(filename);
                break;
            case 2:
                analyzer.displayAllLogs();
                break;
            case 3:
                analyzer.displayStatistics();
                break;
            case 4:
                analyzer.detectSuspiciousIPs();
                break;
            case 5:
                std::cout << "Enter Export filename: ";
                std::getline(std::cin, outputFile);
                analyzer.exportReport(outputFile);
                break;
            case 6:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Invalid Choice" << std::endl;
                break;
        }
    }

    return 0;
}