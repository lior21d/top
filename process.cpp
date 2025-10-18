#include "process.hpp"

Process::Process(const std::string& pid) : m_pid(pid)
{
    initUser();
    initName();
    initPrioNice();
}


Process::~Process()
{

}


std::string Process::getPid() const
{
    return m_pid;
}


void Process::initUser()
{
    std::ifstream statusFile("/proc/" + m_pid + "/status");
    std::string line;
    while (std::getline(statusFile, line)) 
    {
        if (line.rfind("Uid:", 0) == 0) 
        {
                break;
        }
    }
    std::string uid = "";
    for(int i = 5; i < line.length(); i++)
    {
        if(int(line[i]) != 9)
        {
            uid += line[i];
        }
        else
        {
            break;
        }
    }

    std::string comm_str = "/usr/bin/id -nu " + uid;
    FILE *comm = popen(comm_str.c_str(), "r");

    char buf[1024];
    while ( !feof(comm) && fgets(buf,sizeof(buf),comm) )
    {
        buf[strcspn(buf, "\n")] = 0;
    }
    pclose(comm);

    m_user = buf;
}


std::string Process::getUser() const
{
    return m_user;
}


void Process::initName()
{
    std::ifstream statusFile("/proc/" + m_pid + "/comm");
    std::string line;
    while(std::getline(statusFile, line))
    
    m_name = line;
}



std::string Process::getName() const
{
    return m_name;
}


void Process::initPrioNice()
{
    std::ifstream statusFile("/proc/" + m_pid + "/sched");
    std::string line;
    while (std::getline(statusFile, line)) {
        if (line.rfind("prio", 0) == 0) {
            break;
        }
    }
    
    std::string prio = line;
    
    std::size_t prio_start = 0;
    std::size_t pos = prio.find_last_of(' ');
    if (pos != std::string::npos) {
        prio_start = pos + 1;
    }
    
    m_prio = prio.substr(prio_start);
    
}


std::string Process::getPrio() const
{
    return m_prio;
}