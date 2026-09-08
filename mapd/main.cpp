/* 
 * File:   main.cpp
 * Author: ronaldo
 *
 * Created on 6 de abril de 2023, 10:31
 */

#include "MultiSystemExperiment.h"
#include "TP_MultiSystemExperiment.h"
#include "_updateTokenAlgorithms.h"
#include "_agent_energy_system.h"
#include "_energy_charge.h"
#include "_task_path.h"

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
#include "_path_threshold.h"
#include "_pickup_dispersal.h"
#include <string>

#define TRAIN_SEED 1

using namespace std;


void tp_small(
    int map = 0, 
    std::string of = "*"){
        
    std::string resultFile =  
            "./results/small/tp_small_result.csv";
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;   
    std::vector<std::pair<float, float>> thresholds;
    std::vector<_agent_energy_system<float>> agent_energy_systems;
    std::vector<_agent_energy_regime<float>> agent_energy_regimes;

//    thresholds.push_back(std::make_pair(.80f, .80f));
    thresholds.push_back(std::make_pair(.50f, .75f));  // TTP (artigo)
    thresholds.push_back(std::make_pair(.50f, .50f));  // SDT/BTT (artigo)
    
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
    
    
    if(of == "NP"){
        
        tokenIds.push_back("NP");  
        
    }else if(of == "TTP"){
        
        tokenIds.push_back("TTP");
        
    } else if(of == "SDT"){
        
        tokenIds.push_back("SDT");
        
    } else if(of == "*"){
        
        tokenIds.push_back("NP");
        tokenIds.push_back("TTP");
        tokenIds.push_back("SDT");
        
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
            "./results/large/tp_large_result.csv";
    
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
    
    
    if(of == "NP"){
        
        tokenIds.push_back("NP");  
        
    }else if(of == "TTP"){
        
        tokenIds.push_back("TTP");
        
    } else if(of == "SDT"){
        
        tokenIds.push_back("SDT");
        
    } else if(of == "*"){
        
        tokenIds.push_back("NP");
        tokenIds.push_back("TTP");
        tokenIds.push_back("SDT");

    }

    std::vector<_agent_energy_regime<float>> regimes;
    regimes.push_back(_agent_energy_regime<float>(2, 1, 1, 1, 2));
    
    
    
    // [energia neutralizada] um único agent_energy_system basta (aptidão sempre satisfeita)
    float max_charge = 5600.0f;
    std::string str_max_charge = std::to_string(max_charge);
    for(const auto& aer : regimes){
        agent_energy_systems.push_back(_agent_energy_system<float>(
            "large*" + str_max_charge,
            max_charge, .0f, max_charge, .0f, .0f,
            max_charge * 0.5f, max_charge * 0.7f,
            1.0f, 1.5f, 0.25, 1.0f, .01f,
            aer));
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
        10000, // max_step (large: 1000 tarefas)
        100,
        0);

    experiment.run();

    _updateTokenAlgorithms::deleteInstance();
    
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
        
    }else if(str == "tp_large"){

        tp_large(map_index, ofs);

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

