/* 
 * File:   newsimpletest6.cpp
 * Author: ronaldo
 *
 * Created on 8 de dezembro de 2024, 15:18
 */

#include <stdlib.h>
#include <iostream>
#include "_state_action_functions.h"
#include "_energy_task.h"
#include "_makespan_task.h"
#include "_agent_dispersal.h"
#include "_nof_agents.h"
#include "_agents_charging.h"
#include "_energy_critical.h"
#include "_task_demand.h"
#include "_task_frequency.h"
#include "_energy_action.h"
#include "_pickup_dispersal.h"
#include "_carrying_regime_state.h"
#include "_path_threshold.h"
#include "./../../RL/_q_table.h"


/*
 * Simple C++ Test Suite
 */

void testListStates1_2() {
    
    
    _q_table *policy;
    
    load_q_table("./results/small/policy_e", &policy);
    
    
    _state_action_functions sat(5);  
        
    sat.addStateQuestion(_nof_agents(0.02f));
    sat.addStateQuestion(_energy_task(1.0f));

    float c_rate[] = {0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f};
    float thr[] = {.9f, .8f, .7f, .6f, .5f, .4f, .3f, .2f, .1f};
    
    for (int c = 0; c < 6; c++)
        
        for (int i = 0; i < 7; i++)

            for (int j = 2; j < 9; j++) 

                if(i < (j - 1))

                    sat.addActionSetting(_energy_action(thr[i], thr[j], c_rate[c]));  
        
    std::ofstream filestream ("./results/small/policy_e_analysis", std::ofstream::out);
    
    if (filestream.is_open()) {
    
        filestream << sat.nof_state_questions() << " " << sat.nof_actions() << " " << sat.nof_states() << std::endl;
        
        sat.listQuentions([&filestream](const _state_question& q){
            
            filestream << q.id() << std::endl;
            
            return false;
            
        });
        
        sat.listActions([&filestream](const _action_setting& a){
            
            filestream << a.id() << std::endl;
            
            return false;
            
        });

        sat.listStates([policy, &filestream](unsigned stateId, const std::string& str){

            filestream << stateId << ":" << str << ">";
            filestream << policy->getMaxActionId(stateId) << "=";
            filestream << policy->get(stateId, policy->getMaxActionId(stateId)) << std::endl;

        });
    
    }
    
    
    delete policy;
    
    if (true /*check result*/) {
        std::cout << "%TEST_FAILED% time=0 testname=testListStates2 (newsimpletest6) message=error message sample" << std::endl;
    }
    
}

void testListStates1() {
    
    
    _q_table *policy;
    
    load_q_table("./results/test/test_policy", &policy);
    
    _state_action_functions sat(5);
    
//    sat.addStateQuestion(_ttp_threshold( _ttp_threshold::pickup, 1.0f));
//    sat.addStateQuestion(_ttp_threshold( _ttp_threshold::delivery, 1.0f));
//    sat.addStateQuestion(_agent_dispersal(.05f));
    sat.addStateQuestion(_nof_agents(.023f));  
//    sat.addStateQuestion(_pickup_dispersal(.05f));  
    sat.addStateQuestion(_task_demand(1.0f));
//    sat.addStateQuestion(_task_demand_general(1.0f));
    sat.addStateQuestion(_energy_task(1.0f));
//    sat.addStateQuestion(_energy_critical(1.0f));

    float c_rate[] = {0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f};
    float thr[] = {.95f, .9f, .85f, .8f, .75f, .7f, .65f, .6f, .5f, .45f, .4f, .35f, .3f, .25f, .2f, .15f, .1f};
    
    for (int c = 0; c < 6; c++)
    
        for (int i = 0; i < 8; i++)

            for (int j = 8; j < 17; j++)       

                    sat.addActionSetting(_energy_action(thr[i], thr[j], c_rate[c]));
        
    std::ofstream filestream ("./results/test/test_policy_analysis", std::ofstream::out);
    
    if (filestream.is_open()) {
    
        filestream << sat.nof_state_questions() << " " << sat.nof_actions() << " " << sat.nof_states() << std::endl;
        
        sat.listQuentions([&filestream](const _state_question& q){
            
            filestream << q.id() << std::endl;
            
            return false;
            
        });
        
        sat.listActions([&filestream](const _action_setting& a){
            
            filestream << a.id() << std::endl;
            
            return false;
            
        });

        sat.listStates([policy, &filestream](unsigned stateId, const std::string& str){

            filestream << stateId << ":" << str << ">";
            filestream << policy->getMaxActionId(stateId) << "=";
            filestream << policy->get(stateId, policy->getMaxActionId(stateId)) << std::endl;

        });
    
    }
    
    
    delete policy;
    
    if (true /*check result*/) {
        std::cout << "%TEST_FAILED% time=0 testname=testListStates2 (newsimpletest6) message=error message sample" << std::endl;
    }
    
}

void testListStates2() {
    
    
    std::map<std::string, _state_question*> qmap;
//    qmap["./results/test/test_policy_agent_dispersal"] =  _agent_dispersal(.05f).clone();
    qmap["./results/test/test_policy_env_dispersal"] =  _nof_agents(.023f).clone();
//    qmap["./results/test/test_policy_pickup_dispersal"] =  _pickup_dispersal(.05f).clone();
    qmap["./results/test/test_policy_task_demand"] =  _task_demand(1.0f).clone();
//    qmap["./results/test/test_policy_task_demand_general"] =  _task_demand_general(1.0f).clone();
    qmap["./results/test/test_policy_energy_task"] =  _energy_task(1.0f).clone();
//    qmap["./results/test/test_policy_energy_critical"] =  _energy_critical(1.0f).clone();
    
    
    
    
    for (auto const& elem : qmap) {
        
        _q_table *policy;
    
        load_q_table(elem.first, &policy);
    
        _state_action_functions sat(5);
        
        sat.addStateQuestion(*elem.second);
        
        float  c_rate[] = {0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f};
        
        float thr[] = {.95f, .9f, .85f, .8f, .75f, .7f, .65f, .6f, .5f, .45f, .4f, .35f, .3f, .25f, .2f, .15f, .1f};
    
        for (int c = 0; c < 6; c++)
            
            for (int i = 0; i < 8; i++)

                for (int j = 8; j < 17; j++)       

                        sat.addActionSetting(_energy_action(thr[i], thr[j], c_rate[c]));
        
        
        std::ofstream filestream (elem.first + "_analysis", std::ofstream::out);
    
        if (filestream.is_open()) {

            filestream << sat.nof_state_questions() << " " << sat.nof_actions() << " " << sat.nof_states() << std::endl;

            sat.listQuentions([&filestream](const _state_question& q){

                filestream << q.id() << std::endl;

                return false;

            });

            sat.listActions([&filestream](const _action_setting& a){

                filestream << a.id() << std::endl;

                return false;

            });

            sat.listStates([policy, &filestream](unsigned stateId, const std::string& str){

                filestream << stateId << ":" << str << ">";
                filestream << policy->getMaxActionId(stateId) << "=";
                filestream << policy->get(stateId, policy->getMaxActionId(stateId)) << std::endl;

            });

        }


        delete policy;
            
        delete elem.second;
        
    }
    
    if (true /*check result*/) {
        std::cout << "%TEST_FAILED% time=0 testname=testListStates2 (newsimpletest6) message=error message sample" << std::endl;
    }
    
}

int main(int argc, char** argv) {
    std::cout << "%SUITE_STARTING% newsimpletest6" << std::endl;
    std::cout << "%SUITE_STARTED%" << std::endl;

    std::cout << "%TEST_STARTED% testListStates1 (newsimpletest6)" << std::endl;
    testListStates1_2();
    std::cout << "%TEST_FINISHED% time=0 testListStates1 (newsimpletest6)" << std::endl;
    
    std::cout << "%TEST_STARTED% testListStates2 (newsimpletest6)" << std::endl;
//    testListStates2();
    std::cout << "%TEST_FINISHED% time=0 testListStates2 (newsimpletest6)" << std::endl;

    std::cout << "%SUITE_FINISHED% time=0" << std::endl;

    return (EXIT_SUCCESS);
}

