/* 
 * File:   newsimpletest6.cpp
 * Author: ronaldo
 *
 * Created on 30 de novembro de 2024, 08:31
 */

#include <stdlib.h>
#include <iostream>
#include <chrono>

#include "InstanceMap.h"
#include "InstanceTask.h"
#include "RL_SystemExperimentTrain.h"
#include "ThresholdTokenPass.h"
#include "mksp_reward.h"
#include "_energy_dead.h"
#include "_energy_critical.h"
#include "_energy_charged.h"
#include "_task_demand.h"
#include "_task_assigned.h"
#include "_task_running.h"
#include "_agent_dispersal.h"
#include "_thresholds.h"

/*
 * Simple C++ Test Suite
 */

void testRun() {
    
    auto imap = InstanceMap::load("./Instances/test/test_5.map", 8);

    auto itasks = InstanceTask::load("./Instances/test/test_1.task", [imap](unsigned id) {

        return *imap->getMap().getNoBotEndPointById(id);

    });

    itasks->getTaskMap().listTasks([imap](unsigned step, const _task & task) {
        imap->setTaskEndpoint(task.getPickup().GetRow(), task.getPickup().GetColunm());
        imap->setTaskEndpoint(task.getDelivery().GetRow(), task.getDelivery().GetColunm());
        return false;
    });
    
    _energy_charge<int> ec_1(150, 150, 100, 50);
    
    _agent_energy_regime aer_1("R_1", -3, 1, 2, 1, 5);
    
    _agent_energy_system aes_1("ES_1", ec_1, aer_1);
    
    ThresholdTokenPass token(imap->getMap(), imap->getStepMap(), aes_1, .8f, .8f, 500);
    

    
    
    
    _state_action_functions sat(3);
    sat.addStateQuestion(_energy_dead(1.0f));
    sat.addStateQuestion(_energy_critical(1.0f));
    sat.addStateQuestion(_energy_charged(1.0f));
    sat.addStateQuestion(_task_demand(1.0f));
    sat.addStateQuestion(_task_assigned(1.0f));
    sat.addStateQuestion(_task_running(1.0f));
    sat.addStateQuestion(_agent_dispersal(.5f));
    
    
    sat.addActionSetting(_thresholds(.8f, .2f, .8f, .8f, 1.0f));
    sat.addActionSetting(_thresholds(.8f, .2f, .8f, .8f, .5f));
    sat.addActionSetting(_thresholds(.8f, .2f, .8f, .8f, .2f));
    sat.addActionSetting(_thresholds(.8f, .2f, .5f, .5f, 1.0f));
    sat.addActionSetting(_thresholds(.8f, .2f, .5f, .5f, .5f));
    sat.addActionSetting(_thresholds(.8f, .2f, .5f, .5f, .2f));
    sat.addActionSetting(_thresholds(.8f, .2f, .3f, .3f, 1.0f));
    sat.addActionSetting(_thresholds(.8f, .2f, .3f, .3f, .5f));
    sat.addActionSetting(_thresholds(.8f, .2f, .3f, .3f, .2f));
    sat.addActionSetting(_thresholds(.8f, .2f, .5f, .5f, 1.0f));
    sat.addActionSetting(_thresholds(.6f, .4f, .8f, .8f, 1.0f));
    sat.addActionSetting(_thresholds(.6f, .4f, .8f, .8f, .5f));
    sat.addActionSetting(_thresholds(.6f, .4f, .8f, .8f, .2f));
    sat.addActionSetting(_thresholds(.6f, .4f, .5f, .5f, 1.0f));
    sat.addActionSetting(_thresholds(.6f, .4f, .5f, .5f, .5f));
    sat.addActionSetting(_thresholds(.6f, .4f, .5f, .5f, .2f));
    sat.addActionSetting(_thresholds(.6f, .4f, .3f, .3f, 1.0f));
    sat.addActionSetting(_thresholds(.6f, .4f, .3f, .3f, .5f));
    sat.addActionSetting(_thresholds(.6f, .4f, .3f, .3f, .2f));
    sat.addActionSetting(_thresholds(.6f, .6f, .5f, .5f, 1.0f));
    sat.addActionSetting(_thresholds(.6f, .2f, .8f, .8f, 1.0f));
    sat.addActionSetting(_thresholds(.6f, .2f, .8f, .8f, .5f));
    sat.addActionSetting(_thresholds(.6f, .2f, .8f, .8f, .2f));
    sat.addActionSetting(_thresholds(.6f, .2f, .5f, .5f, 1.0f));
    sat.addActionSetting(_thresholds(.6f, .2f, .5f, .5f, .5f));
    sat.addActionSetting(_thresholds(.6f, .2f, .5f, .5f, .2f));
    sat.addActionSetting(_thresholds(.6f, .2f, .3f, .3f, 1.0f));
    sat.addActionSetting(_thresholds(.6f, .2f, .3f, .3f, .5f));
    sat.addActionSetting(_thresholds(.6f, .2f, .3f, .3f, .2f));
    sat.addActionSetting(_thresholds(.6f, .2f, .5f, .5f, 1.0f));
    
    
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    
    
    mksp_reward reward;
    
    
    RL_SystemExperimentTrain rL_SystemExperimentTrain(
        "test_train",
        "test_policy",
        seed,
        itasks->getTaskMap(),
        token,
        sat,
        reward,            
        300,
        2000);
    
    rL_SystemExperimentTrain.run();
    
    delete imap;
    delete itasks;
    
    
    if (true /*check result*/) {
        std::cout << "%TEST_FAILED% time=0 testname=testRun (newsimpletest6) message=error message sample" << std::endl;
    }
}

int main(int argc, char** argv) {
    std::cout << "%SUITE_STARTING% newsimpletest6" << std::endl;
    std::cout << "%SUITE_STARTED%" << std::endl;

    std::cout << "%TEST_STARTED% testRun (newsimpletest6)" << std::endl;
    testRun();
    std::cout << "%TEST_FINISHED% time=0 testRun (newsimpletest6)" << std::endl;

    std::cout << "%SUITE_FINISHED% time=0" << std::endl;

    return (EXIT_SUCCESS);
}

