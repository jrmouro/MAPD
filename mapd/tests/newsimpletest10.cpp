/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/testFiles/simpletest.cpp to edit this template
 */

/* 
 * File:   newsimpletest10.cpp
 * Author: ronaldo
 *
 * Created on 10 de outubro de 2025, 15:00
 */

#include <stdlib.h>
#include <iostream>
#include "_energy_charge.h"

/*
 * Simple C++ Test Suite
 */

typedef float CHARGE_UNIT;

void test_energy_charge() {
    
    CHARGE_UNIT current_level = 50.0f;
    CHARGE_UNIT minimum_level = .0f;
    CHARGE_UNIT maximum_level = 100.0f;
    CHARGE_UNIT charging = .0f; 
    CHARGE_UNIT consumption = .0f;
    
    CHARGE_UNIT cumulate = 2.0f; 
    CHARGE_UNIT expend = 1.0f;
    
    _energy_charge<CHARGE_UNIT> energy_charge(current_level, minimum_level, maximum_level, charging, consumption, 1.5f, 0.25f, 1.0f, .01f);
        
    int aux[] = {10, 15, 20, 5, 40, 35, 50, 10, 10, 15, 25, 10, 35, 40, 10};
    
    bool aux2 = false;
    
    for (int i = 0; i < 15; i++) {
        
        if(aux2)
        
            for (int j = 0; j < aux[i]; j++) energy_charge.updateCurrentLevel(expend);
                
        else
            
            for (int j = 0; j < aux[i]; j++) energy_charge.cumulate(cumulate);
        
        aux2 = !aux2;

    }

    
    std::cout <<  energy_charge << std::endl;
    std::cout <<  energy_charge.getDegradation() << std::endl;
    std::cout <<  energy_charge.getCharging_count() << std::endl;
    
    if (true /*check result*/) {
        std::cout << "%TEST_FAILED% time=0 testname=test_energy_charge (newsimpletest10) message=error message sample" << std::endl;
    }
    
}



int main(int argc, char** argv) {
    std::cout << "%SUITE_STARTING% newsimpletest10" << std::endl;
    std::cout << "%SUITE_STARTED%" << std::endl;

    std::cout << "%TEST_STARTED% test_energy_charge (newsimpletest10)" << std::endl;
    test_energy_charge();
    std::cout << "%TEST_FINISHED% time=0 test_energy_charge (newsimpletest10)" << std::endl;

    

    std::cout << "%SUITE_FINISHED% time=0" << std::endl;

    return (EXIT_SUCCESS);
}

