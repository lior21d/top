#include <iostream>
#include <string>
#include <cstdio> 
#include <fstream>
#include <bits/stdc++.h>
#include "process.hpp"

bool isStringNum(const std::string& str)
{
    return !str.empty() && std::all_of(str.begin(), str.end(), ::isdigit);
}


void getlsProc(std::vector<std::string>& proc_list)
{
    FILE *proc = popen("/bin/ls /proc","r");
    char buf[1024];
    while ( !feof(proc) && fgets(buf,sizeof(buf),proc) )
    {
        buf[strcspn(buf, "\n")] = 0;
        if(isStringNum(buf))
        {
           proc_list.push_back(buf);
        }
    }
    pclose(proc);
}


void initProcesses(std::vector<Process*>& processes, std::vector<std::string>& proc_list)
{
    for(const std::string& proc : proc_list)
    {
        processes.push_back(new Process(proc));
    }
}


int main()
{
    std::vector<std::string> proc_list;
    getlsProc(proc_list);

    std::vector<Process*> processes;
    initProcesses(processes, proc_list);
    
    std::cout << "PID" << "\t" << "USER" << "\t" << "PR" << std::endl;
    for(Process* proc : processes)
    {
        std::cout << proc->getPid() << "\t" << proc->getUser() << "\t" << proc->getPrio() << std::endl;
    }
    return 0;
}