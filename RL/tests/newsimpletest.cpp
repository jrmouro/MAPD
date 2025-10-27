/* 
 * File:   newsimpletest.cpp
 * Author: ronaldo
 *
 * Created on 22 de novembro de 2024, 15:11
 */

#include <stdlib.h>
#include <iostream>

#include "_q_table.h"

/*
 * Simple C++ Test Suite
 */

_q_table table(3, 3);

void test1() {
        
    std::cout << "newsimpletest test 1" << std::endl;
    
    table.set(0,0,.5f);
    table.set(1,1,.8f);
    
    save_q_table(table, "test_table");
    
    _q_table *t = nullptr;
    
    bool flag = load_q_table("test_table", &t);
    
    
    
    if(flag){
    
        std::cout << *t << std::endl;

        delete t;
    
    }
    
    
}

void test2() {
    std::cout << "newsimpletest test 2" << std::endl;
    std::cout << "%TEST_FAILED% time=0 testname=test2 (newsimpletest) message=error message sample" << std::endl;
}

int main(int argc, char** argv) {
    std::cout << "%SUITE_STARTING% newsimpletest" << std::endl;
    std::cout << "%SUITE_STARTED%" << std::endl;

    std::cout << "%TEST_STARTED% test1 (newsimpletest)" << std::endl;
    test1();
    std::cout << "%TEST_FINISHED% time=0 test1 (newsimpletest)" << std::endl;

    std::cout << "%TEST_STARTED% test2 (newsimpletest)\n" << std::endl;
    test2();
    std::cout << "%TEST_FINISHED% time=0 test2 (newsimpletest)" << std::endl;

    std::cout << "%SUITE_FINISHED% time=0" << std::endl;

    return (EXIT_SUCCESS);
}

