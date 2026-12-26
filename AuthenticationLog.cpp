#include "AuthenticationLog.h"
#include <iostream>
#include <iomanip>

AuthenticationLog::AuthenticationLog(){
    timestamp = "";
    username = "";
    ipAddress = "";
    status = "";
}

std::string AuthenticationLog::getTimestamp() const{
    return timestamp;
}

std::string AuthenticationLog::getUsername() const{
    return username;
}

std::string AuthenticationLog::getIpAddress() const{
    return ipAddress;
}

std::string AuthenticationLog::getStatus() const{
    return status;
}

AuthenticationLog::AuthenticationLog(const std::string& stamp, const std::string& name, const std::string& IP, const std::string& state) {
    timestamp = stamp;
    username = name;
    ipAddress = IP;
    status = state;
}

void AuthenticationLog::setTimestamp(const std::string& stamp){
    timestamp = stamp;
}

void AuthenticationLog::setUsername(const std::string& name){
    username = name;
}

void AuthenticationLog::setIpAddress(const std::string& IP){
    ipAddress = IP;
}

void AuthenticationLog::setStatus(const std::string& state){
    status = state;
}

void AuthenticationLog::display() const {
    std::cout << std::left
              << std::setw(22) << timestamp
              << std::setw(16) << username
              << std::setw(17) << ipAddress
              << status << '\n';
}