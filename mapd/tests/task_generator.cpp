/* 
 * File:   newsimpletest6.cpp
 * Author: ronaldo
 *
 * Created on 5 de dezembro de 2024, 15:22
 */

#include <stdlib.h>
#include <iostream>

#include "InstanceMap.h"
#include "InstanceTask.h"
#include "_task_instance_generator.h"
/*
 * Simple C++ Test Suite
 */

void test1() {
    
    _task_instance_generator tig05(.05f);   
    tig05(1, "./Instances/test/test_28.task", "./Instances/generate/test/test_05.task"); 
    tig05(1, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_05.task");
        
    _task_instance_generator tig5(.5f);   
    tig5(5, "./Instances/test/test_28.task", "./Instances/generate/test/test_5.task"); 
    tig5(5, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_5.task");
    
    _task_instance_generator tig3(.3f);   
    tig3(3, "./Instances/test/test_28.task", "./Instances/generate/test/test_3.task"); 
    tig3(3, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_3.task");
    
    _task_instance_generator tig4(.4f);   
    tig4(4, "./Instances/test/test_28.task", "./Instances/generate/test/test_4.task"); 
    tig4(4, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_4.task");    
    
    _task_instance_generator tig1(.1f);   
    tig1(1, "./Instances/test/test_28.task", "./Instances/generate/test/test_1.task"); 
    tig1(1, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_1.task");    
    
    _task_instance_generator tig6(.6f);   
    tig6(6, "./Instances/test/test_28.task", "./Instances/generate/test/test_6.task"); 
    tig6(6, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_6.task");    
    
    _task_instance_generator tig7(.7f);   
    tig7(7, "./Instances/test/test_28.task", "./Instances/generate/test/test_7.task"); 
    tig7(7, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_7.task");
    
    _task_instance_generator tig8(.8f);   
    tig8(8, "./Instances/test/test_28.task", "./Instances/generate/test/test_8.task"); 
    tig8(8, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_8.task");    
    
    _task_instance_generator tig9(.9f);   
    tig9(9, "./Instances/test/test_28.task", "./Instances/generate/test/test_9.task"); 
    tig9(9, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_9.task");    
    
    _task_instance_generator tig2(.2f);   
    tig2(2, "./Instances/test/test_28.task", "./Instances/generate/test/test_2.task"); 
    tig2(2, "./Instances/small/kiva-500.task", "./Instances/generate/small/kiva_2.task"); 
    
    
    auto imap = InstanceMap::load("./Instances/test/test_5.map", 8);

    auto itasks = InstanceTask::load("./Instances/generate/test/test_2.task", [imap](unsigned id) {

        return *imap->getMap().getNoBotEndPointById(id);

    });

    itasks->getTaskMap().listTasks([imap](unsigned step, const _task & task) {
        imap->setTaskEndpoint(task.getPickup().GetRow(), task.getPickup().GetColunm());
        imap->setTaskEndpoint(task.getDelivery().GetRow(), task.getDelivery().GetColunm());
        
        std::cout << task << std::endl;
        
        return false;
    });
    
    
    
    
    std::cout << "newsimpletest6 test 1" << std::endl;
}

void test3() {
    
    _task_instance_generator tig02(.02f);   
    tig02(1, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_02.task");
    
    _task_instance_generator tig05(.05f);   
    tig05(1, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_05.task"); 
        
    _task_instance_generator tig5(.5f);   
    tig5(5, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_5.task"); 
    
    _task_instance_generator tig3(.3f);   
    tig3(3, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_3.task"); 
    
    _task_instance_generator tig4(.4f);   
    tig4(4, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_4.task");    
    
    _task_instance_generator tig1(.1f);   
    tig1(1, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_1.task");    
    
    _task_instance_generator tig6(.6f);   
    tig6(6, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_6.task");    
    
    _task_instance_generator tig7(.7f);   
    tig7(7, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_7.task"); 
    
    _task_instance_generator tig8(.8f);   
    tig8(8, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_8.task");     
    
    _task_instance_generator tig9(.9f);   
    tig9(9, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_9.task");     
    
    _task_instance_generator tig2(.2f);   
    tig2(2, "./Instances/test2/test_100.task", "./Instances/generate/test2/test_2.task");  
    
    
    auto imap = InstanceMap::load("./Instances/test2/test_20.map", 8);

    auto itasks = InstanceTask::load("./Instances/generate/test2/test_2.task", [imap](unsigned id) {

        return *imap->getMap().getNoBotEndPointById(id);

    });

    itasks->getTaskMap().listTasks([imap](unsigned step, const _task & task) {
        imap->setTaskEndpoint(task.getPickup().GetRow(), task.getPickup().GetColunm());
        imap->setTaskEndpoint(task.getDelivery().GetRow(), task.getDelivery().GetColunm());
        
        std::cout << task << std::endl;
        
        return false;
    });
    
    
    
    
    std::cout << "newsimpletest6 test 3" << std::endl;
}

void test4() {
    
    _task_instance_generator tig02(.2f);   
    tig02(1, "./Instances/test2/test_100.task", "./Instances/test2/test_0.2.task");
    
    _task_instance_generator tig05(.5f);   
    tig05(1, "./Instances/test2/test_100.task", "./Instances/test2/test_0.5.task"); 
        
    _task_instance_generator tig5(1.0f);   
    tig5(5, "./Instances/test2/test_100.task", "./Instances/test2/test_1.0.task"); 
    
    _task_instance_generator tig3(2.0f);   
    tig3(3, "./Instances/test2/test_100.task", "./Instances/test2/test_2.0.task"); 
    
    _task_instance_generator tig4(5.0f);   
    tig4(4, "./Instances/test2/test_100.task", "./Instances/test2/test_5.0.task");    
    
    _task_instance_generator tig1(10.f);   
    tig1(1, "./Instances/test2/test_100.task", "./Instances/test2/test_10.0.task");    
    
     
    
    
    auto imap = InstanceMap::load("./Instances/test2/test_20.map", 8);

    auto itasks = InstanceTask::load("./Instances/generate/test2/test_2.task", [imap](unsigned id) {

        return *imap->getMap().getNoBotEndPointById(id);

    });

    itasks->getTaskMap().listTasks([imap](unsigned step, const _task & task) {
        imap->setTaskEndpoint(task.getPickup().GetRow(), task.getPickup().GetColunm());
        imap->setTaskEndpoint(task.getDelivery().GetRow(), task.getDelivery().GetColunm());
        
        std::cout << task << std::endl;
        
        return false;
    });
    
    
    
    
    std::cout << "newsimpletest6 test 4" << std::endl;
}

void test2() {
    std::cout << "newsimpletest6 test 4" << std::endl;
    std::cout << "%TEST_FAILED% time=0 testname=test2 (newsimpletest6) message=error message sample" << std::endl;
}

int main(int argc, char** argv) {
    std::cout << "%SUITE_STARTING% newsimpletest6" << std::endl;
    std::cout << "%SUITE_STARTED%" << std::endl;

//    std::cout << "%TEST_STARTED% test1 (newsimpletest6)" << std::endl;
//    test1();
//    std::cout << "%TEST_FINISHED% time=0 test1 (newsimpletest6)" << std::endl;
//
//    std::cout << "%TEST_STARTED% test2 (newsimpletest6)\n" << std::endl;
//    test2();
//    std::cout << "%TEST_FINISHED% time=0 test2 (newsimpletest6)" << std::endl;
    
//    std::cout << "%TEST_STARTED% test2 (newsimpletest6)\n" << std::endl;
//    test3();
//    std::cout << "%TEST_FINISHED% time=0 test2 (newsimpletest6)" << std::endl;

    std::cout << "%TEST_STARTED% test4 (newsimpletest6)\n" << std::endl;
    test4();
    std::cout << "%TEST_FINISHED% time=0 test4 (newsimpletest6)" << std::endl;
    
    std::cout << "%SUITE_FINISHED% time=0" << std::endl;

    return (EXIT_SUCCESS);
}

