/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/testFiles/simpletest.cpp to edit this template
 */

/* 
 * File:   newsimpletest7.cpp
 * Author: ronaldo
 *
 * Created on 21 de abril de 2025, 08:36
 */

#include <stdlib.h>
#include <iostream>
#include "../_endpointsPathAlgorithm.h"
#include "../InstanceMap.h"

/*
 * Simple C++ Test Suite
 */

void test1() {
    
    auto mapFilename = "./Instances/test/test_5t.map";
    
    auto imap = InstanceMap::load(mapFilename, 10);
    
    
            
    std::cout << imap->getMap() << std::endl;
    std::cout << *(_endpointsDistanceAlgorithm*)(imap->getMap().getEndpointsPathAlgorithm()) << std::endl;
    
    
    imap->getMap().listEndpoints([imap](const _site& s1){
        
        
        imap->getMap().listEndpoints([imap, &s1](const _site& s2){
            
            auto dist = imap->getMap().getEndpointsPathAlgorithm()->solve_distance(s1, s2);
            
            std::cout << s1 << " -> " << s2 << ": " << dist << std::endl;
        
            return false;
            
        });
        
        return false;
        
    });
    
    
    delete imap;
    
    std::cout << "newsimpletest7 test 1" << std::endl;
}

void test2() {
    std::cout << "newsimpletest7 test 2" << std::endl;
    std::cout << "%TEST_FAILED% time=0 testname=test2 (newsimpletest7) message=error message sample" << std::endl;
}

int main(int argc, char** argv) {
    std::cout << "%SUITE_STARTING% newsimpletest7" << std::endl;
    std::cout << "%SUITE_STARTED%" << std::endl;

    std::cout << "%TEST_STARTED% test1 (newsimpletest7)" << std::endl;
    test1();
    std::cout << "%TEST_FINISHED% time=0 test1 (newsimpletest7)" << std::endl;

    std::cout << "%TEST_STARTED% test2 (newsimpletest7)\n" << std::endl;
    test2();
    std::cout << "%TEST_FINISHED% time=0 test2 (newsimpletest7)" << std::endl;

    std::cout << "%SUITE_FINISHED% time=0" << std::endl;

    return (EXIT_SUCCESS);
}

