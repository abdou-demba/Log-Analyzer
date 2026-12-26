#ifndef AUTHENTICATIONLOG_H
#define AUTHENTICATIONLOG_H
#include <string>


class AuthenticationLog {
    private:
        std::string timestamp, username, ipAddress, status;

    public:
        AuthenticationLog();
        std::string getTimestamp() const;
        std::string getUsername() const;
        std::string getIpAddress() const;
        std::string getStatus() const;

        AuthenticationLog(const std::string& stamp,
            const std::string& name,
            const std::string& IP,
            const std::string& state);

        void setTimestamp(const std::string& stamp);
        void setUsername(const std::string& name);
        void setIpAddress(const std::string& IP);
        void setStatus(const std::string& state);
        
        void display() const;
};

#endif 