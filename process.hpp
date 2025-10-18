#ifndef PROCESS_HPP
#define PROCESS_HPP
#include <iostream>
#include <string>
#include <cstdio> 
#include <fstream>
#include <bits/stdc++.h>

class Process 
{
public:
    Process(const std::string& pid);
    ~Process();
    std::string getPid() const;
    void initUser();
    std::string getUser() const;
    void initName();
    std::string getName() const;
    void initPrioNice();
    std::string getPrio() const;
    std::string getNice() const;

private:
    std::string m_pid;
    std::string m_user;
    std::string m_name;
    std::string m_prio;
    std::string m_nice;
};



#endif // PROCESS_HPP