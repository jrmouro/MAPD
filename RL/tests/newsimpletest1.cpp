/* 
 * File:   newsimpletest1.cpp
 * Author: ronaldo
 *
 * Created on 25 de novembro de 2024, 01:02
 */

#include <stdlib.h>
#include <iostream>
#include "agent.h"
#include "_q_learning.h"

/*
 * Simple C++ Test Suite
 */

void testAgent() {
    unsigned x;
    unsigned y;
    const env e(5, 24);
    agent _agent(0, 0, e);    
    _q_table policy(25, 4, .0f);    
    _q_learning ql(.8f, .6f, .5f, 1000);
    _q_learning ql2(.1f, .0f, .5f, 1000);
    
    ql.train(_agent, policy, 1000, 1);
    
    ql2.cexec(_agent, policy, 
            [](unsigned step, const _rl_agent& _agent, const _q_table& policy){
                
                agent* ag = (agent*)&_agent;
                
                std::cout << step << ": " << *ag << std::endl;
                
            });
            
    
    std::cout << policy << std::endl;
    
    if (true /*check result*/) {
        std::cout << "%TEST_FAILED% time=0 testname=testAgent (newsimpletest1) message=error message sample" << std::endl;
    }
}

int main(int argc, char** argv) {
    std::cout << "%SUITE_STARTING% newsimpletest1" << std::endl;
    std::cout << "%SUITE_STARTED%" << std::endl;

    std::cout << "%TEST_STARTED% testAgent (newsimpletest1)" << std::endl;
    testAgent();
    std::cout << "%TEST_FINISHED% time=0 testAgent (newsimpletest1)" << std::endl;

    std::cout << "%SUITE_FINISHED% time=0" << std::endl;

    return (EXIT_SUCCESS);
}

