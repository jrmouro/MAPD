/* 
 * File:   main.cpp
 * Author: ronaldo
 *
 * Created on 6 de abril de 2023, 10:31
 */

#include "MultiSystemExperiment.h"
#include "TP_MultiSystemExperiment.h"
#include "RL_train_MultiSystemExperiment.h"
#include "RL_exec_MultiSystemExperiment.h"
#include "_updateTokenAlgorithms.h"
#include "_agent_energy_system.h"
#include "_energy_charge.h"
#include "_task_path.h"

#include "energy_reward.h"
#include "makespan_reward.h"
#include "servicetime_reward.h"
#include "degradation_reward.h"
#include "_task_frequency.h"
#include "_energy_task.h"
#include "_makespan_task.h"
#include "_energy_critical.h"
#include "_carrying_regime_state.h"
#include "_energy_critical.h"
#include "_agents_charging.h"
#include "_task_demand.h"
#include "_agent_dispersal.h"
#include "_task_assigned.h"
#include "_nof_agents.h"
#include "_energy_action.h"
#include "_path_threshold.h"
#include "_pickup_dispersal.h"
#include <string>

#define TRAIN_SEED 1

using namespace std;


void tp_test(
    int map = 0, 
    std::string of = "*"){
        
    std::string resultFile =  
            "./results/test/tp_test_result_TP_500.csv";
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;
    std::vector<std::pair<float, float>> thresholds;
        
    switch(map){
        case 1:
            mapFilenames.push_back("./Instances/test/test_2.map");
            break;
        case 2:
            mapFilenames.push_back("./Instances/test/test_3.map");
            break;
        case 3:
            mapFilenames.push_back("./Instances/test/test_4.map");
            break;
        case 4:
            mapFilenames.push_back("./Instances/test/test_4.map");
        break;        
        default:
            mapFilenames.push_back("./Instances/test/test_2.map");
            mapFilenames.push_back("./Instances/test/test_3.map");
            mapFilenames.push_back("./Instances/test/test_4.map");
            mapFilenames.push_back("./Instances/test/test_5.map");
    }
    
    taskFilenames.push_back("./Instances/test/test_0.2.task");
    taskFilenames.push_back("./Instances/test/test_0.5.task");
    taskFilenames.push_back("./Instances/test/test_1.task");
    taskFilenames.push_back("./Instances/test/test_2.task");
    taskFilenames.push_back("./Instances/test/test_5.task");
    
    
    tokenIds.push_back("TP"); 
    
    std::vector<_agent_energy_system<float>> agent_energy_systems;
    std::vector<_agent_energy_regime<float>> agent_energy_regimes;
    
    agent_energy_regimes.push_back(_agent_energy_regime<float>(20, 1, 10, 1, 20));       
    
    unsigned max_charge = 1400; // (21 + 35) * 10
    std::string str_max_charge = std::to_string(max_charge);   
    
    
    float charging_c_rates[] = {1.0f, 1.5f, 2.0f, 2.5f};
    float thr[] = {.9f, .8f, .7f, .6f, .5f, .4f, .3f, .2f, .1f};
    
    for (int c = 0; c < 1; c++) {
            
        for (int i = 0; i < 6; i++)

            for (int j = 4; j < 9; j++) {

                if(i < (j - 2)){

                    std::string strc = std::to_string(charging_c_rates[c]);
                    std::string stri = std::to_string(thr[i]);
                    std::string strj = std::to_string(thr[j]);

                    while(strc[strc.size() - 1] == '0' && strc.size() > 4)strc.pop_back();
                    while(stri[stri.size() - 1] == '0' && stri.size() > 4)stri.pop_back();
                    while(strj[strj.size() - 1] == '0' && strj.size() > 4)strj.pop_back();

                    for(const auto& aer: agent_energy_regimes){

                        agent_energy_systems.push_back(_agent_energy_system<float>(
                            strj + "<-->" + stri + ":" + str_max_charge + ":" + strc, 
                            max_charge * .1f, // current level
                            .0f,
                            max_charge, // maximum level
                            .0f,
                            .0f,
                            max_charge*thr[i], // charged level
                            max_charge*thr[j],
                            charging_c_rates[c],
                            1.5f, 
                            0.25,
                            1.0f, 
                            .01f,
                            aer)); 

                    }  

                }

        }
    
    }
              
    auto experiment = TP_MultiSystemExperiment(
        resultFile,
        tokenIds,
        thresholds,
        taskFilenames,                      
        mapFilenames,                      
        agent_energy_systems,  
        500,            
        true,
        5000, // max_step
        100,
        0);                              
           
    experiment.run();
    
    _updateTokenAlgorithms::deleteInstance();
    
}



void rl_small_exec(
    int map = 0, 
    std::string of = "*"){
        
    std::string resultFile =  
            "./results/small/rl_small_result_TP_500_560_2_1_1_1_servicetime.csv";
    
std::vector<std::string> mapFilenames, taskFilenames, tokenIds;   
    std::vector<std::pair<float, float>> thresholds;
    std::vector<_agent_energy_system<float>> agent_energy_systems;
    std::vector<_agent_energy_regime<float>> agent_energy_regimes;
            
//    thresholds.push_back(std::make_pair(.8f, .8f));
//    thresholds.push_back(std::make_pair(.8f, .5f));
//    thresholds.push_back(std::make_pair(.5f, .5f));
//    thresholds.push_back(std::make_pair(.5f, .75f)); 
    
    switch(map){
        case 1:
            mapFilenames.push_back("./Instances/small/kiva-10-500-5.map");
            break;
        case 2:
            mapFilenames.push_back("./Instances/small/kiva-20-500-5.map");
            break;
        case 3:
            mapFilenames.push_back("./Instances/small/kiva-30-500-5.map");
            break;
        case 4:
            mapFilenames.push_back("./Instances/small/kiva-40-500-5.map");
        break;
        case 5:
            mapFilenames.push_back("./Instances/small/kiva-50-500-5.map");
        break;
        default:
            mapFilenames.push_back("./Instances/small/kiva-10-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-20-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-30-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-40-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-50-500-5.map");
    }
    
    taskFilenames.push_back("./Instances/small/kiva-0.2.task");
    taskFilenames.push_back("./Instances/small/kiva-0.5.task");
    taskFilenames.push_back("./Instances/small/kiva-1.task");
    taskFilenames.push_back("./Instances/small/kiva-2.task");
    taskFilenames.push_back("./Instances/small/kiva-5.task");
    taskFilenames.push_back("./Instances/small/kiva-10.task");
    
    
    float max_charge = 5600.0f; // (21 + 35) * 10 * 100 
    float charging_c_rate = 1.5f;   
        
    _agent_energy_regime<float> agent_energy_regime(20.0f, 1.0f, 10.0f, 1.0f, 20.0f);
    agent_energy_systems.push_back(_agent_energy_system<float>(
        "0.10<-->0.30:560.0",
        max_charge * .5f, 
        .0f,
        max_charge, // maximum level
        .0f,
        .0f, 
        max_charge*.3f, 
        max_charge*.1f,
        charging_c_rate,
        1.5f, 
        0.25, 
        1.0f, 
        .01f,
        agent_energy_regime));
                        
    if(of == "TP"){
        
        tokenIds.push_back("TP");  
        
    }else if(of == "TTP"){
        
        tokenIds.push_back("TTP");
        
    } else if(of == "BTT"){
        
        tokenIds.push_back("BTT");
        
    } else if(of == "*"){
        
        tokenIds.push_back("TP");
//        tokenIds.push_back("TTP");
//        tokenIds.push_back("BTT");
        
    }
        
//    energy_reward reward;
//    makespan_reward reward;
//    servicetime_reward reward;
    degradation_reward reward;
    
    _state_action_functions sat(3);    

    sat.addStateQuestion(_path_threshold(_path_threshold::pickup));
    sat.addStateQuestion(_path_threshold(_path_threshold::delivery));
    sat.addStateQuestion(_nof_agents(0.02f));
    sat.addStateQuestion(_task_frequency(0.01f));
    sat.addStateQuestion(_energy_task(1.0f));
    sat.addStateQuestion(_agents_charging(1.0f));
        
    float c_rate[] = {1.0f, 2.0f, 3.0f};
    float thr[] = {.9f, .8f, .7f, .6f, .5f, .4f, .3f, .2f, .1f};
    
    for (int c = 0; c < 3; c++) 
    
        for (int i = 0; i < 7; i++)

            for (int j = 4; j < 9; j++) 

                if(i < (j - 1))

                    sat.addActionSetting(_energy_action(c_rate[c], thr[i], thr[j])); 

    
          
    auto experiment = RL_exec_MultiSystemExperiment(
        resultFile,
        tokenIds,
        thresholds,
        taskFilenames,                      
        mapFilenames,                      
        agent_energy_systems,  
        500,
        200,
        0,
        "./results/small/servicetime_policy",
        sat,
        reward,
        6000);                              
           
    experiment.run();
    
    _updateTokenAlgorithms::deleteInstance();
    
}

void rl_small_train(
    int map = 0, 
    std::string heuristic = "*",
    std::string policyFilename = "policy",
    unsigned nofEpisodes = 1000,
    int seed = 123){
        
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;   
    std::vector<std::pair<float, float>> thresholds;
    std::vector<_agent_energy_system<float>> agent_energy_systems;
    std::vector<_agent_energy_regime<float>> agent_energy_regimes;
    
    float metas[] = {.9f, .8f, .7f, .6f, .5f, .4f, .3f, .2f, .1f, .0f};
    
    for (int i = 0; i < 10; i++) {
        
        for (int j = 0; j < 10; j++) {
            
            thresholds.push_back(std::make_pair(metas[i], metas[j]));

        }


    }

    switch(map){
        case 1:
            mapFilenames.push_back("./Instances/small/kiva-10-500-5.map");
            break;
        case 2:
            mapFilenames.push_back("./Instances/small/kiva-20-500-5.map");
            break;
        case 3:
            mapFilenames.push_back("./Instances/small/kiva-30-500-5.map");
            break;
        case 4:
            mapFilenames.push_back("./Instances/small/kiva-40-500-5.map");
        break;
        case 5:
            mapFilenames.push_back("./Instances/small/kiva-50-500-5.map");
        break;
        default:
            mapFilenames.push_back("./Instances/small/kiva-10-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-20-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-30-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-40-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-50-500-5.map");
    }
        
    taskFilenames.push_back("./Instances/generate/small/kiva_05.task");
    taskFilenames.push_back("./Instances/generate/small/kiva_1.task");
    taskFilenames.push_back("./Instances/generate/small/kiva_2.task");
    taskFilenames.push_back("./Instances/generate/small/kiva_3.task");
    taskFilenames.push_back("./Instances/generate/small/kiva_4.task");
    taskFilenames.push_back("./Instances/generate/small/kiva_5.task");
    taskFilenames.push_back("./Instances/generate/small/kiva_6.task");
    taskFilenames.push_back("./Instances/generate/small/kiva_7.task");
    taskFilenames.push_back("./Instances/generate/small/kiva_8.task");
    taskFilenames.push_back("./Instances/generate/small/kiva_9.task");
    
    
    
    float max_charge = 5600.0f; // (21 + 35) * 10 * 100 
    float charging_c_rate = 1.0f; 
    
    _agent_energy_regime<float> agent_energy_regime(20.0f, 1.0f, 10.0f, 1.0f, 20.0f);
        
    agent_energy_systems.push_back(_agent_energy_system<float>(
        "0.10<-->0.30:5600.0:1.0",
        max_charge, 
        .0f,
        max_charge, // maximum level
        .0f,
        .0f, 
        max_charge*.3f, 
        max_charge*.1f,
        charging_c_rate,
        1.5f, 
        0.25, 
        1.0f, 
        .01f,
        agent_energy_regime));
                    
    if(heuristic == "TTP"){
        
        tokenIds.push_back("TTP");
        
    } else if(heuristic == "TP"){
        
        tokenIds.push_back("TP");
        
    } else if(heuristic == "BTT"){
        
        tokenIds.push_back("BTT");
        
    } else if(heuristic == "*"){
        
        tokenIds.push_back("TP");
//        tokenIds.push_back("TTP");
//        tokenIds.push_back("BTT");
        
    }

//    energy_reward reward;
    makespan_reward reward;
//    servicetime_reward reward;
//    degradation_reward reward;
    
    _state_action_functions sat(3);    

    sat.addStateQuestion(_path_threshold(_path_threshold::pickup));
    sat.addStateQuestion(_path_threshold(_path_threshold::delivery));
    sat.addStateQuestion(_nof_agents(0.02f));
    sat.addStateQuestion(_task_frequency(0.01f));
    sat.addStateQuestion(_energy_task(1.0f));
    sat.addStateQuestion(_agents_charging(1.0f));
    
    float c_rate[] = {1.0f, 2.0f, 3.0f};
    float thr[] = {.9f, .8f, .7f, .6f, .5f, .4f, .3f, .2f, .1f};
    
    for (int c = 0; c < 3; c++) 
    
        for (int i = 0; i < 7; i++)

            for (int j = 4; j < 9; j++) 

                if(i < (j - 1))

                    sat.addActionSetting(_energy_action(c_rate[c], thr[i], thr[j]));

                       
   
    
          
    auto experiment = RL_train_MultiSystemExperiment(
        tokenIds,
        thresholds,
        taskFilenames,                      
        mapFilenames,                      
        agent_energy_systems,  
        50,
        200,
        0,
        seed,
        "./results/small/policies/" + policyFilename,
            sat,
            reward,
            4000,
            nofEpisodes,
            .1f, // alfa
            1.0f,
            0.99907f,
            0.01f,
            .9f, // gama
            [](int episode, const _rl_agent& agent, const _q_table&){
        
                std::cout << "train episode: " << episode << std::endl;

                _system_rl_agent* sa = (_system_rl_agent*)&agent;


                std::cout << " - AssignedTask: " << sa->getToken().getAssignedTaskAmount() << std::endl;
                std::cout << " - RunningTask: " << sa->getToken().getRunningTaskAmount() << std::endl;
                std::cout << " - FinishedTask: " << sa->getToken().getRealFinishedTaskAmount() << std::endl;
                std::cout << " - PendingTask: " << sa->getToken().getPendingTaskAmount() << std::endl;
                std::cout << " - BackwardTask: " << sa->getToken().getBackwardTaskAmount() << std::endl;
                std::cout << " - energyExpenditure: " << sa->getToken().energyExpenditure() << std::endl;
                std::cout << " - energyCharging: " << sa->getToken().energyCharging() << std::endl;
                std::cout << " - nof dead agents: " << sa->getToken().nof_dead_agents() << std::endl;
                std::cout << " - makespan: " << sa->getToken().getCurrentStep() << std::endl;



            });                              
           
    experiment.run();
    
    _updateTokenAlgorithms::deleteInstance();
    
}

void tp_small(
    int map = 0, 
    std::string of = "*"){
        
    std::string resultFile =  
            "./results/small/tp_small_result_TP_50_mm.csv";    
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;   
    std::vector<std::pair<float, float>> thresholds;
    std::vector<_agent_energy_system<float>> agent_energy_systems;
    std::vector<_agent_energy_regime<float>> agent_energy_regimes;

//    thresholds.push_back(std::make_pair(.80f, .80f));
//    thresholds.push_back(std::make_pair(.50f, .75f));
    
    switch(map){
        case 1:
            mapFilenames.push_back("./Instances/small/kiva-10-500-5.map");
            break;
        case 2:
            mapFilenames.push_back("./Instances/small/kiva-20-500-5.map");
            break;
        case 3:
            mapFilenames.push_back("./Instances/small/kiva-30-500-5.map");
            break;
        case 4:
            mapFilenames.push_back("./Instances/small/kiva-40-500-5.map");
        break;
        case 5:
            mapFilenames.push_back("./Instances/small/kiva-50-500-5.map");
        break;
        default:
            mapFilenames.push_back("./Instances/small/kiva-10-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-20-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-30-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-40-500-5.map");
            mapFilenames.push_back("./Instances/small/kiva-50-500-5.map");
    }
    
    taskFilenames.push_back("./Instances/small/kiva-0.2.task");
    taskFilenames.push_back("./Instances/small/kiva-0.5.task");
    taskFilenames.push_back("./Instances/small/kiva-1.task");
    taskFilenames.push_back("./Instances/small/kiva-2.task");
    taskFilenames.push_back("./Instances/small/kiva-5.task");
    taskFilenames.push_back("./Instances/small/kiva-10.task");
    
    
    if(of == "TP"){
        
        tokenIds.push_back("TP");  
        
    }else if(of == "TTP"){
        
        tokenIds.push_back("TTP");
        
    } else if(of == "BTT"){
        
        tokenIds.push_back("BTT");
        
    } else if(of == "*"){
        
        tokenIds.push_back("TP");
        tokenIds.push_back("TTP");
        tokenIds.push_back("BTT");
        
    }
    
    std::vector<_agent_energy_regime<float>> regimes;
    
    regimes.push_back(_agent_energy_regime<float>(20.0f, 1.0f, 10.0f, 1.0f, 20.0f));       
    
    float max_charge = 5600.0f; // (21 + 35) * 10
    std::string str_max_charge = std::to_string(max_charge);   
    
    
    float c_rate[] = {1.0f, 2.0f, 3.0f};
    float thr[] = {.9f, .8f, .7f, .6f, .5f, .4f, .3f, .2f, .1f};
    
    for (int l = 0; l < 9; l++) {
        
        std::string strl = std::to_string(thr[l]);
        while(strl[strl.size() - 1] == '0' && strl.size() > 4)strl.pop_back();
    
        for (int c = 0; c < 3; c++) {//6
            
            std::string strc = std::to_string(c_rate[c]);
            while(strc[strc.size() - 1] == '0' && strc.size() > 4)strc.pop_back();

            for (int i = 0; i < 7; i++) {//7
                
                std::string stri = std::to_string(thr[i]);
                while(stri[stri.size() - 1] == '0' && stri.size() > 4)stri.pop_back();

                for (int j = 4; j < 9; j++) {//9

                    if(i < (j - 2)){
                        
                        std::string strj = std::to_string(thr[j]);                        
                        while(strj[strj.size() - 1] == '0' && strj.size() > 4)strj.pop_back();

                        for(const auto& aer: regimes){

                            agent_energy_systems.push_back(_agent_energy_system<float>(
                                strl + "*" + str_max_charge + ":" + strj + "<-->" + stri + "::" + strc, 
                                max_charge, // current level
                                .0f,
                                max_charge, // maximum level
                                .0f,
                                .0f,
                                max_charge*thr[i], // charged level
                                max_charge*thr[j],
                                c_rate[c],
                                1.5f, 
                                0.25, 
                                1.0f, 
                                .01f,
                                aer)); 

                        } 

                    }
                }
            }

        }
    
    }
              
    auto experiment = TP_MultiSystemExperiment(
        resultFile,
        tokenIds,
        thresholds,
        taskFilenames,                      
        mapFilenames,                      
        agent_energy_systems,  
        50,            
        true,
        5800, // max_step
        100,
        0);                              
           
    experiment.run();
    
    _updateTokenAlgorithms::deleteInstance();
    
}

void tp_large(
    int map = 0, 
    std::string of = "*"){
        
    std::string resultFile =  
            "./results/large/tp_large_result_TP_50_debug.csv";    
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;   
    std::vector<std::pair<float, float>> thresholds;
    std::vector<_agent_energy_system<float>> agent_energy_systems;
    std::vector<_agent_energy_regime<float>> agent_energy_regimes;
    
    thresholds.push_back(std::make_pair(.5f, .5f));
    
    switch(map){
        case 1:
            mapFilenames.push_back("./Instances/large/kiva-100-1000-50.map");
            break;
        case 2:
            mapFilenames.push_back("./Instances/large/kiva-200-1000-50.map");
            break;
        case 3:
            mapFilenames.push_back("./Instances/large/kiva-300-1000-50.map");
            break;
        case 4:
            mapFilenames.push_back("./Instances/large/kiva-400-1000-50.map");
        break;
        case 5:
            mapFilenames.push_back("./Instances/large/kiva-500-1000-50.map");
        break;
        default:
            mapFilenames.push_back("./Instances/large/kiva-100-1000-50.map");
            mapFilenames.push_back("./Instances/large/kiva-200-1000-50.map");
            mapFilenames.push_back("./Instances/large/kiva-300-1000-50.map");
            mapFilenames.push_back("./Instances/large/kiva-400-1000-50.map");
            mapFilenames.push_back("./Instances/large/kiva-500-1000-50.map");
    }
    
    taskFilenames.push_back("./Instances/large/kiva-1000-50.task");
    
    
    if(of == "TP"){
        
        tokenIds.push_back("TP");  
        
    }else if(of == "TTP"){
        
        tokenIds.push_back("TTP");
        
    } else if(of == "BTT"){
        
        tokenIds.push_back("BTT");
        
    } else if(of == "*"){
        
        tokenIds.push_back("TP");
//        tokenIds.push_back("TTP");
//        tokenIds.push_back("BTT");
        
    }
    
    std::vector<_agent_energy_regime<float>> regimes;
    regimes.push_back(_agent_energy_regime<float>(2, 1, 1, 1, 2));
    
    
    
//    unsigned max_charge0 = 5000, max_charge1 = 7500, max_charge2 = 9000000; 
//    std::string str_max_charge0 = std::to_string(max_charge0);
//    std::string str_max_charge1 = std::to_string(max_charge1);
//    std::string str_max_charge2 = std::to_string(max_charge2);    
//    
////    float thr[] = {.7f, .65f, .6f, .55f, .5f, .45f, .4f, .35f, .3f, .25f};
////    float thr[] = {.5f, .4f, .3f};
//    float thr[] = {.3f};
//        
//    for (int i = 0; i < 1; i++){
//
//
//            std::string stri = std::to_string(thr[i]);
//            std::string strj = std::to_string(.2f);
//
//            while(stri[stri.size() - 1] == '0' && stri.size() > 4)stri.pop_back();
//            while(strj[strj.size() - 1] == '0' && strj.size() > 4)strj.pop_back();
//            
//            for(const auto& aer: regimes){
//
//                agent_energy_systems.push_back(_agent_energy_system(strj + "<-->" + stri + ":" + str_max_charge2, ec_2, aer)); 
//            
//            }
//
//        
//    }
//          
//    auto experiment = TP_MultiSystemExperiment(
//        resultFile,
//        tokenIds,
//        thresholds,
//        taskFilenames,                      
//        mapFilenames,                      
//        agent_energy_systems,  
//        50,            
//        true,
//        5000, // max_step
//        50,
//        0);                              
//           
//    experiment.run();
//    
//    _updateTokenAlgorithms::deleteInstance();
    
}




int main(int argc, char** argv) {
    
    
    int seed = std::chrono::system_clock::now().time_since_epoch().count();
    unsigned nofEpisodes = 60;
    
//    char* instance = "rl_test_exec";
//    char* instance = "rl_test_train";
//    char* instance = "tp_tes1.0ft";
    
//    char* instance = "tp_test";
//    char* instance = "rl_test2_train";
//    char* instance = "rl_test2_exec";
    
    
//    char* instance = "rl_small_exec";
//        char* instance = "rl_small_train";
      char* instance = "tp_small";
//      char* instance = "tp_large";
    char* of = "*"; // * -> all obj func
    
    unsigned evaltype = 2;
    unsigned validity = 5000;    
    int map_index = 0; // 0 -> all maps
    
    if(argc > 1){
        instance = argv[1];
        if(argc > 2){
            of = argv[2];
            if(argc > 3){
                map_index = atoi(argv[3]);
                if(argc > 4){
                    evaltype = atoi(argv[4]);
                    if(argc > 5){
                        validity = atoi(argv[5]);
                    }
                }
            }
        }
    }
    
    std::string str(instance);
    std::string ofs(of);
    
    if(str == "tp_small"){
        
        tp_small(map_index, ofs);
        
    } else if(str == "tp_test"){
        
        tp_test(map_index, ofs);
        
    }else if(str == "tp_large"){
        
        tp_large(map_index, ofs);
        
    }else if(str == "rl_small_train"){
                
        for (int i = 0; i < nofEpisodes/20; i++) {
            seed = std::chrono::system_clock::now().time_since_epoch().count();        
            rl_small_train(0, "*", "makespan_policy", nofEpisodes, seed);
        }
        
    }else if(str == "rl_small_exec"){
        
        rl_small_exec(map_index, ofs);
        
    }else{        
    
        try {
            std::ostringstream stream;
            stream << "invalid instance group name: " << std::string(instance);
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
    }

    return 0;
    
}

