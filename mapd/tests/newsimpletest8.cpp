/* 
 * File:   newsimpletest8.cpp
 * Author: ronaldo
 *
 * Created on 16 de junho de 2025, 05:38
 */

#include <stdlib.h>
#include <iostream>
#include "./../../RL/_q_table.h"

/*
 * Simple C++ Test Suite
 */

void test1() {
    std::cout << "newsimpletest8 test 1" << std::endl;
    
    _q_table *policy_1, *policy_2, *policy_3, *policy_4, *policy_5;//, *policy;
    
//    load_q_table("./results/small/policy", &policy);
    
    load_q_table("./results/small/policy_1", &policy_1);
    load_q_table("./results/small/policy_2", &policy_2);
    load_q_table("./results/small/policy_3", &policy_3);
    load_q_table("./results/small/policy_4", &policy_4);
    load_q_table("./results/small/policy_5", &policy_5);
        
    _q_table policy(policy_1->nofStates(), policy_1->nof_actions());
    
    policy.joint(*policy_1);
    policy.joint(*policy_2);
    policy.joint(*policy_3);
    policy.joint(*policy_4);
    policy.joint(*policy_5);
    
    save_q_table(policy, "./results/small/policy");
    
    delete policy_1;
    delete policy_2;
    delete policy_3;
    delete policy_4;
    delete policy_5;
    
//    delete policy;
}

void test2() {
    std::cout << "newsimpletest8 test 2" << std::endl;
    std::cout << "%TEST_FAILED% time=0 testname=test2 (newsimpletest8) message=error message sample" << std::endl;
}

int main(int argc, char** argv) {
    std::cout << "%SUITE_STARTING% newsimpletest8" << std::endl;
    std::cout << "%SUITE_STARTED%" << std::endl;

    std::cout << "%TEST_STARTED% test1 (newsimpletest8)" << std::endl;
    test1();
    std::cout << "%TEST_FINISHED% time=0 test1 (newsimpletest8)" << std::endl;

    std::cout << "%TEST_STARTED% test2 (newsimpletest8)\n" << std::endl;
    test2();
    std::cout << "%TEST_FINISHED% time=0 test2 (newsimpletest8)" << std::endl;

    std::cout << "%SUITE_FINISHED% time=0" << std::endl;

    return (EXIT_SUCCESS);
}

