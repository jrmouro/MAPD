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
#include "_agentsTasksAllocator.h"
#include "_ga_solutionAllocator.h"
#include "_ga_balanced_solution.h"
#include "_nsga.h"
#include "_ga_real_of.h"
#include "_task_path.h"
#include "_ga_estimate_of_path_count.h"
#include "_ga_estimate_of_path_check.h"
#include "_ga_estimate_of_path_collision.h"
#include "_ga_estimate_of_path_task_endpoint.h"
#include "_ga_best_solution_selector.h"
#include "mksp_reward.h"
#include "_energy_critical.h"
#include "_energy_charged.h"
#include "_task_demand.h"
#include "_agent_dispersal.h"
#include "_pickup_dispersal.h"
#include "_env_dispersal.h"
#include "_thresholds.h"
#include <string>

using namespace std;

void rl_test_exec(
    int map = 0, 
    std::string of = "*", 
    _ga_solution::EvalType evaltype = _ga_solution::EvalType::balanced){
        
    std::string resultFile =  
            "./results/rl_test_result_" + of 
            + "_" + std::to_string(map)
            + "_" + std::to_string((unsigned)evaltype)  
            + ".csv";
    

    int seed = 1;
                
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;   
    std::vector<std::pair<float, float>> thresholds;
    std::vector<_agent_energy_system> agent_energy_systems;
            
    thresholds.push_back(std::make_pair(.8f, .8f));
    
    switch(map){
        
        case 2:
            mapFilenames.push_back("./Instances/test/test_2.map");
            break;
        case 3:
            mapFilenames.push_back("./Instances/test/test_3.map");
            break;
        case 4:
            mapFilenames.push_back("./Instances/test/test_4.map");
            break;
        case 5:
            mapFilenames.push_back("./Instances/test/test_5.map");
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
    taskFilenames.push_back("./Instances/test/test_28.task");
    
    
    _energy_charge<int> ec_1(150, 150, 100, 50);
    
    _agent_energy_regime aer_1("R_1", -3, 1, 2, 1, 5);
    
    _agent_energy_system aes_1("ES_1", ec_1, aer_1);
    
    agent_energy_systems.push_back(aes_1);
                    
    if(of == "TTP"){
        
        tokenIds.push_back("TTP");
        
    } else if(of == "BTT"){
        
        tokenIds.push_back("BTT");
        
    } else if(of == "*"){
        
        tokenIds.push_back("TTP");
        tokenIds.push_back("BTT");
        
    }
    
    mksp_reward reward;
    
    _state_action_functions sat(3);
    
    sat.addStateQuestion(_energy_critical(1.0f));
    sat.addStateQuestion(_energy_charged(1.0f));
    sat.addStateQuestion(_task_demand(1.0f));
    sat.addStateQuestion(_agent_dispersal());
    sat.addStateQuestion(_env_dispersal());
    sat.addStateQuestion(_pickup_dispersal());
    
    float thr[] = {.8f, .5f, .2f, 1.0f};
    
    for (int i = 0; i < 2; i++) {
        
        for (int j = 1; j < 3; j++) {
            
            if(thr[i] != thr[j]){
                
                for (int l = 0; l < 3; l++) {
                    
                    for (int h = 0; h < 3; h++) {
                        
                        for (int k = 0; k < 4; k++) {
                            
                            sat.addActionSetting(_thresholds(thr[i], thr[j], thr[l], thr[h], thr[k]));

                        }                       

                    }

                }
                
            }

        }

    }

    
          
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
        seed,
        "test_policy",
            sat,
            reward,
            500,
            2000,
            .3f,
            .6f,
            .2f);                              
           
    experiment.run();
    
    _updateTokenAlgorithms::deleteInstance();
    
}

void rl_test_train(
    int map = 0, 
    std::string of = "*", 
    _ga_solution::EvalType evaltype = _ga_solution::EvalType::balanced){
        
    std::string resultFile =  
            "./results/rl_test_result_" + of 
            + "_" + std::to_string(map)
            + "_" + std::to_string((unsigned)evaltype)  
            + ".csv";
    

    int seed = 58968773;
                
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;   
    std::vector<std::pair<float, float>> thresholds;
    std::vector<_agent_energy_system> agent_energy_systems;
    
    
    thresholds.push_back(std::make_pair(.8f, .8f));
    
    switch(map){
        
        case 2:
            mapFilenames.push_back("./Instances/test/test_2.map");
            break;
        case 3:
            mapFilenames.push_back("./Instances/test/test_3.map");
            break;
        case 4:
            mapFilenames.push_back("./Instances/test/test_4.map");
            break;
        case 5:
            mapFilenames.push_back("./Instances/test/test_5.map");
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
    taskFilenames.push_back("./Instances/test/test_28.task");
    
    
//    _energy_charge<int> ec_1(150, 150, 100, 50);
    _energy_charge<int> ec_1(300, 300, 100, 50);
    
    _agent_energy_regime aer_1("R_1", -3, 1, 2, 1, 5);
    
    _agent_energy_system aes_1("ES_1", ec_1, aer_1);
    
    agent_energy_systems.push_back(aes_1);
                    
    if(of == "TTP"){
        
        tokenIds.push_back("TTP");
        
    } else if(of == "BTT"){
        
        tokenIds.push_back("BTT");
        
    } else if(of == "*"){
        
        tokenIds.push_back("TTP");
        tokenIds.push_back("BTT");
        
    }
    
    mksp_reward reward;
    
    _state_action_functions sat(3);
    
    sat.addStateQuestion(_energy_critical(1.0f));
    sat.addStateQuestion(_energy_charged(1.0f));
    sat.addStateQuestion(_task_demand(1.0f));
    sat.addStateQuestion(_agent_dispersal());
    sat.addStateQuestion(_env_dispersal());
    sat.addStateQuestion(_pickup_dispersal());
    
    float thr[] = {.8f, .5f, .2f, 1.0f};
    
    for (int i = 0; i < 2; i++) {
        
        for (int j = 1; j < 3; j++) {
            
            if(thr[i] != thr[j]){
                
                for (int l = 0; l < 3; l++) {
                    
                    for (int h = 0; h < 3; h++) {
                        
                        for (int k = 0; k < 4; k++) {
                            
                            sat.addActionSetting(_thresholds(thr[i], thr[j], thr[l], thr[h], thr[k]));

                        }                       

                    }

                }
                
            }

        }

    }
    
          
    auto experiment = RL_train_MultiSystemExperiment(
        resultFile,
        tokenIds,
        thresholds,
        taskFilenames,                      
        mapFilenames,                      
        agent_energy_systems,  
        500,
        200,
        0,
        seed,
        "test_policy",
            sat,
            reward,
            500,
            20000,
            .3f,
            .8f,
            .2f,
            [](int episode, const _rl_agent& agent, const _q_table&){
        
                std::cout << "train episode: " << episode << std::endl;

                _system_rl_agent* sa = (_system_rl_agent*)&agent;


                std::cout << " - AssignedTask: " << sa->getToken().getAssignedTaskAmount() << std::endl;
                std::cout << " - RunningTask: " << sa->getToken().getRunningTaskAmount() << std::endl;
                std::cout << " - FinishedTask: " << sa->getToken().getFinishedTaskAmount() << std::endl;
                std::cout << " - PendingTask: " << sa->getToken().getPendingTaskAmount() << std::endl;
                std::cout << " - BackwardTask: " << sa->getToken().getBackwardTaskAmount() << std::endl;
                std::cout << " - energyExpenditure: " << sa->getToken().energyExpenditure() << std::endl;
                std::cout << " - energyCharging: " << sa->getToken().energyCharging() << std::endl;
                std::cout << " - makespan: " << sa->getToken().getCurrentStep() << std::endl;



            });                              
           
    experiment.run();
    
    _updateTokenAlgorithms::deleteInstance();
    
}



void tp_test(
    int map = 0, 
    std::string of = "*", 
    _ga_solution::EvalType evaltype = _ga_solution::EvalType::balanced){
        
    std::string resultFile =  
            "./results/tp_test_result_" + of 
            + "_" + std::to_string(map)
            + "_" + std::to_string((unsigned)evaltype)  
            + ".csv";
    

    
                
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;   
    std::vector<std::pair<float, float>> thresholds;
    std::vector<_agent_energy_system> agent_energy_systems;
    std::vector<_agentsTasksAllocator*> agentsTasksAllocators;
    
//    thresholds.push_back(std::make_pair(1.0f, 1.0f));
    thresholds.push_back(std::make_pair(.8f, .8f));
//    thresholds.push_back(std::make_pair(.5f, .5f));
//    thresholds.push_back(std::make_pair(.3f, .3f));
//    thresholds.push_back(std::make_pair(.8f, .3f));
//    thresholds.push_back(std::make_pair(.3f, .8f));      
//    thresholds.push_back(std::make_pair(.0f, .0f));
    
    switch(map){
        
        case 2:
            mapFilenames.push_back("./Instances/test/test_2.map");
            break;
        case 3:
            mapFilenames.push_back("./Instances/test/test_3.map");
            break;
        case 4:
            mapFilenames.push_back("./Instances/test/test_4.map");
            break;
        case 5:
            mapFilenames.push_back("./Instances/test/test_5.map");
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
    taskFilenames.push_back("./Instances/test/test_28.task");
    
    
    _energy_charge<int> ec_1(150, 150, 100, 50);
    
    _agent_energy_regime aer_1("R_1", -3, 1, 2, 1, 5);
    
    _agent_energy_system aes_1("ES_1", ec_1, aer_1);
    
    agent_energy_systems.push_back(aes_1);
                    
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
          
    auto experiment = TP_MultiSystemExperiment(
        resultFile,
        tokenIds,
        thresholds,
        taskFilenames,                      
        mapFilenames,                      
        agent_energy_systems,  
        500,
        200,
        0);                              
           
    experiment.run();
    
    _updateTokenAlgorithms::deleteInstance();
    
}

void test(
    int map = 0, 
    std::string of = "*", 
    _ga_solution::EvalType evaltype = _ga_solution::EvalType::balanced, 
    unsigned validity = 1000000){
        
    std::string resultFile =  
            "./results/test_result_" + of 
            + "_" + std::to_string(map)
            + "_" + std::to_string((unsigned)evaltype) 
            + "_" + std::to_string(validity) 
            + ".csv";
    

    
    unsigned myints[] = {3};
    
//    unsigned myints[] = {
//        1258,7365,77179,201234,
//        145,2345,97679,231234,
//        1753,9845,77679,591234,
//        3,87,7715679, 2011,
//        1685,2345,87679,297234,
//        101,3045,67609,899234,
//        17,8885,70679,291734};
            
    
    std::vector<unsigned> seeds (myints, myints + sizeof(myints) / sizeof(unsigned));    
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;   
    std::vector<std::pair<float, float>> thresholds;
    std::vector<_agent_energy_system> agent_energy_systems;
    std::vector<_agentsTasksAllocator*> agentsTasksAllocators;
    
    thresholds.push_back(std::make_pair(1.0f, 1.0f));
    thresholds.push_back(std::make_pair(.8f, .8f));
    thresholds.push_back(std::make_pair(.5f, .5f));
    thresholds.push_back(std::make_pair(.3f, .3f));
    thresholds.push_back(std::make_pair(.8f, .3f));
    thresholds.push_back(std::make_pair(.3f, .8f));      
    thresholds.push_back(std::make_pair(.0f, .0f));
    
    switch(map){
        
        case 2:
            mapFilenames.push_back("./Instances/test/test_2.map");
            break;
        case 3:
            mapFilenames.push_back("./Instances/test/test_3.map");
            break;
        case 4:
            mapFilenames.push_back("./Instances/test/test_4.map");
            break;
        case 5:
            mapFilenames.push_back("./Instances/test/test_5.map");
            break;            
        case 13:
//            mapFilenames.push_back("./Instances/test/test_prob.map");
            break;
        default:
            
            mapFilenames.push_back("./Instances/test/test_2.map");
            mapFilenames.push_back("./Instances/test/test_3.map");
            mapFilenames.push_back("./Instances/test/test_4.map");
            mapFilenames.push_back("./Instances/test/test_5.map");
            
            
    }
        
//    taskFilenames.push_back("./Instances/test/test_0.2.task");
//    taskFilenames.push_back("./Instances/test/test_0.5.task");
//    taskFilenames.push_back("./Instances/test/test_1.task");
//    taskFilenames.push_back("./Instances/test/test_2.task");    ;
//    taskFilenames.push_back("./Instances/test/test_5.task");
//    taskFilenames.push_back("./Instances/test/test_prob.task");
    taskFilenames.push_back("./Instances/test/test_28.task");
    
    
    _energy_charge<int> ec_1(20000, 20000, 15000, 3000);
    
    _agent_energy_regime aer_1("R_1", 0, 1, 3, 1, 7);
    
    _agent_energy_system aes_1("ES_1", ec_1, aer_1);
    
    agent_energy_systems.push_back(aes_1);
        
    _ga_real_of ga_real_of;
    
    _ga_estimate_of_path_task_endpoint ga_estimate_of_path_task_endpoint_p(false, 1, 2, 4);
    _ga_estimate_of_path_task_endpoint ga_estimate_of_path_task_endpoint(true, 1, 2, 4);
    
    _ga_estimate_of_path_collision ga_estimate_of_path_collision_p(false, 1, 2, 4);
    _ga_estimate_of_path_count ga_estimate_of_path_count_p(false, 1, 2, 4);
    _ga_estimate_of_path_check ga_estimate_of_path_check_p(false, 1, 2, 4);
    _ga_estimate_of_path_collision ga_estimate_of_path_collision(true, 1, 2, 4);
    _ga_estimate_of_path_count ga_estimate_of_path_count(true, 1, 2, 4);
    _ga_estimate_of_path_check ga_estimate_of_path_check(true, 1, 2, 4);
    
    _ga_best_solution_selector select_solution(evaltype);    
//        
    _ga_solutionAllocator ga_solutionAllocator("Greedy", validity);
    
    _nsga nsga_estimative_path_task_endpoint_p(
            "task",
            select_solution,
            ga_estimate_of_path_task_endpoint_p,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 49;
                
            },
            20, 10,  validity, .5f, .5f, .5f, .3f,  .3f, 1);
            
    _nsga nsga_estimative_path_task_endpoint(
            "task",
            select_solution,
            ga_estimate_of_path_task_endpoint,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 49;
                
            },
            20, 10,  validity, .5f, .5f, .5f, .3f,  .3f, 1);
    
    _nsga nsga_estimative_path_collision_p(
            "coll",
            select_solution,
            ga_estimate_of_path_collision_p,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 49;
                
            },
            20, 10,  validity, .5f, .5f, .5f, .3f,  .3f, 1);
            
    _nsga nsga_estimative_path_count_p(
            "count",
            select_solution,
            ga_estimate_of_path_count_p,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 49;
                
            },
            20, 10,  validity, .5f, .5f, .5f, .3f,  .3f, 1);
            
            
    _nsga nsga_estimative_path_check_p(
            "check",
            select_solution,
            ga_estimate_of_path_check_p,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 49;
                
            },
            20, 10,  validity, .5f, .5f, .5f, .3f,  .3f, 1);
                    
    _nsga nsga_estimative_path_collision(
            "coll",
            select_solution,
            ga_estimate_of_path_collision,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 49;
                
            },
            20, 10,  validity, .5f, .5f, .5f, .3f,  .3f, 1);
            
    _nsga nsga_estimative_path_count(
            "count",
            select_solution,
            ga_estimate_of_path_count,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 49;
                
            },
            20, 10,  validity, .5f, .5f, .5f, .3f,  .3f, 1);
            
            
    _nsga nsga_estimative_path_check(
            "check",
            select_solution,
            ga_estimate_of_path_check,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 49;
                
            },
            20, 10,  validity, .5f, .5f, .5f, .3f,  .3f, 1);
                            
    _nsga nsga_real(
            "real",
            select_solution,
            ga_real_of,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 100;
                
            },
            60, 30,  validity, .5f, .5f, .5f, .3f,  .3f, 1);
            
    if(of == "G-G"){

        tokenIds.push_back("GAT");        
        agentsTasksAllocators.push_back(&ga_solutionAllocator);     
        
    } else if(of == "GP-G"){
        
        tokenIds.push_back("GATP");
        agentsTasksAllocators.push_back(&ga_solutionAllocator);     
        
    } else if(of == "G-E"){
        
        tokenIds.push_back("GAT");
//        agentsTasksAllocators.push_back(&ga_solutionAllocator);  
        agentsTasksAllocators.push_back(&nsga_estimative_path_collision);
        agentsTasksAllocators.push_back(&nsga_estimative_path_task_endpoint);
        agentsTasksAllocators.push_back(&nsga_estimative_path_count); 
        agentsTasksAllocators.push_back(&nsga_estimative_path_check);   
        
    } else if(of == "GP-E"){
        
        tokenIds.push_back("GATP"); 
        agentsTasksAllocators.push_back(&nsga_estimative_path_task_endpoint_p);
        agentsTasksAllocators.push_back(&nsga_estimative_path_collision_p);
        agentsTasksAllocators.push_back(&nsga_estimative_path_count_p); 
        agentsTasksAllocators.push_back(&nsga_estimative_path_check_p);   
        
    } else if(of == "G-R"){
        
        tokenIds.push_back("GAT");
        agentsTasksAllocators.push_back(&nsga_real);
        
    } else if(of == "GP-R"){
        
        tokenIds.push_back("GATP");
        agentsTasksAllocators.push_back(&nsga_real);
        
    }else if(of == "RG-G"){
        
        tokenIds.push_back("RGAT");
        agentsTasksAllocators.push_back(&ga_solutionAllocator);  
        
    } else if(of == "RGP-G"){
        
        tokenIds.push_back("RGATP");
        agentsTasksAllocators.push_back(&ga_solutionAllocator);  
        
    }else if(of == "RG-R"){
        
        tokenIds.push_back("RGAT");
//        agentsTasksAllocators.push_back(&ga_solutionAllocator);
        agentsTasksAllocators.push_back(&nsga_real);
        
    } else if(of == "RGP-R"){
        
        tokenIds.push_back("RGATP");
        agentsTasksAllocators.push_back(&nsga_real);
        
    } else if(of == "TP"){
        
        tokenIds.push_back("TP");
        tokenIds.push_back("TTP");
        tokenIds.push_back("BTT");
        
    } else {
            
//        tokenIds.push_back("GAT");
        tokenIds.push_back("RGAT");
//        agentsTasksAllocators.push_back(&ga_solutionAllocator);
        agentsTasksAllocators.push_back(&nsga_real); 
        
    }
          
    auto experiment = MultiSystemExperiment(
        resultFile,
        seeds,
        tokenIds,
        thresholds,
        taskFilenames,                      
        mapFilenames,                      
        agent_energy_systems,              
        agentsTasksAllocators,
        500,
        3,
        100,                               
        0);                              
           
    experiment.run();
    
    _updateTokenAlgorithms::deleteInstance();
    
}

void small(int map = 0, 
    std::string of = "*", 
    _ga_solution::EvalType evaltype = _ga_solution::EvalType::balanced, 
    unsigned validity = 1000000){
    
    std::string resultFile =  
            "./results/_small_result_" + of 
            + "_" + std::to_string(map)
            + "_" + std::to_string((unsigned)evaltype) 
            + "_" + std::to_string(validity) 
            + ".csv";
    
//    unsigned myints[] = {
//        1258,7365,77179,201234,
//        145,2345,97679,231234,
//        1753,9845,77679,591234,
//        3,87,7715679, 2011,
//        1685,2345,87679,297234,
//        101,3045,67609,899234,
//        17,8885,70679,291734};
    
    unsigned myints[] = {1};
    
    
    std::vector<unsigned> seeds (myints, myints + sizeof(myints) / sizeof(unsigned));
    
    std::vector<std::string> mapFilenames, taskFilenames, tokenIds;
    std::vector<std::pair<float, float>> thresholds;    
    std::vector<_agent_energy_system> agent_energy_systems;
    std::vector<_agentsTasksAllocator*> agentsTasksAllocators;   
    
    
    float pickup = .0f;
    
    for (int i = 0; i < 10; i++) {
        
        float delivery = .0f;
        
        for (int j = 0; j < 10; j++) {
            
            thresholds.push_back(std::make_pair(pickup, delivery));            
            
            delivery += 0.1;
            
        }
        
        pickup += 0.1;
    }

    
//    thresholds.push_back(std::make_pair(1.0f, 1.0f));
//    thresholds.push_back(std::make_pair(.8f, .8f));
//    thresholds.push_back(std::make_pair(.5f, .5f));
//    thresholds.push_back(std::make_pair(.3f, .3f));
//    thresholds.push_back(std::make_pair(.8f, .3f));
//    thresholds.push_back(std::make_pair(.3f, .8f));
//    thresholds.push_back(std::make_pair(.0f, .0f));
    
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
    
//    taskFilenames.push_back("./Instances/small/kiva-0.2.task");
//    taskFilenames.push_back("./Instances/small/kiva-0.5.task");
//    taskFilenames.push_back("./Instances/small/kiva-1.task");
//    taskFilenames.push_back("./Instances/small/kiva-2.task");
//    taskFilenames.push_back("./Instances/small/kiva-5.task");
//    taskFilenames.push_back("./Instances/small/kiva-10.task");
    taskFilenames.push_back("./Instances/small/kiva-500.task");
    
    
    _energy_charge<int> ec_1(80000000, 80000000, 60000000, 4000000);
    
    _agent_energy_regime aer_1("R_1", 0, 1, 3, 1, 7);
    
    _agent_energy_system aes_1("ES_1", ec_1, aer_1);
    
    agent_energy_systems.push_back(aes_1);
        
    _ga_real_of ga_real_of;
    
    unsigned p1 = 1, p2 = 2, p3 = 4;
    
    _ga_estimate_of_path_task_endpoint ga_estimate_of_path_task_endpoint_p(false, p1, p2, p3);
    _ga_estimate_of_path_task_endpoint ga_estimate_of_path_task_endpoint(true, p1, p2, p3);
    
    _ga_estimate_of_path_collision ga_estimate_of_path_collision_p(false, p1, p2, p3);
    _ga_estimate_of_path_count ga_estimate_of_path_count_p(false, p1, p2, p3);
    _ga_estimate_of_path_check ga_estimate_of_path_check_p(false, p1, p2, p3);
    _ga_estimate_of_path_collision ga_estimate_of_path_collision(true, p1, p2, p3);
    _ga_estimate_of_path_count ga_estimate_of_path_count(true, p1, p2, p3);
    _ga_estimate_of_path_check ga_estimate_of_path_check(true, p1, p2, p3);
    
    _ga_best_solution_selector select_solution(evaltype);  
        
    _ga_solutionAllocator ga_solutionAllocator("Greedy", validity);
    
    _nsga nsga_estimative_path_task_endpoint_p(
            "task",
            select_solution,
            ga_estimate_of_path_task_endpoint_p,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 29;
                
            },  20,   10,  validity, .5f, .5f, .5f,  .3f,  .3f, 1);
            
    _nsga nsga_estimative_path_task_endpoint(
            "task",
            select_solution,
            ga_estimate_of_path_task_endpoint,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
//                 return time_span.count() > 5.0 || generation > 99;
                 return generation > 29;
                
            },  20,   10,  validity, .5f, .5f, .5f,  .3f,  .3f, 1);
    
    _nsga nsga_estimative_path_collision_p(
            "coll",
            select_solution,
            ga_estimate_of_path_collision_p,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                                
//                return time_span.count() > 300.0 || generation > 50;
                return generation > 29;
                
            },  20,   10,  validity, .5f, .5f, .5f,  .3f,  .3f, 1);
                
    _nsga nsga_estimative_path_count_p(
            "count",
            select_solution,
            ga_estimate_of_path_count_p,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                                
//                return time_span.count() > 300.0 || generation > 50;
                return generation > 29;
                
            },  20,   10,  validity, .5f, .5f, .5f,  .3f,  .3f, 1);
            
    _nsga nsga_estimative_path_check_p(
            "check",
            select_solution,
            ga_estimate_of_path_check_p,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                                
//                return time_span.count() > 300.0 || generation > 50;
                return generation > 29;
                
            },  20,   10,  validity, .5f, .5f, .5f,  .3f,  .3f, 1);
       
    _nsga nsga_estimative_path_collision(
            "coll",
            select_solution,
            ga_estimate_of_path_collision,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                                
//                return time_span.count() > 300.0 || generation > 50;
                return generation > 29;
                
            },  20,   10,  validity, .5f, .5f, .5f,  .3f,  .3f, 1);
                
    _nsga nsga_estimative_path_count(
            "count",
            select_solution,
            ga_estimate_of_path_count,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                                
//                return time_span.count() > 300.0 || generation > 50;
                return generation > 29;
                
            },  20,   10,  validity, .5f, .5f, .5f,  .3f,  .3f, 1);
            
    _nsga nsga_estimative_path_check(
            "check",
            select_solution,
            ga_estimate_of_path_check,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                                
//                return time_span.count() > 300.0 || generation > 50;
                return generation > 29;
                
            },  20,   10,  validity, .5f, .5f, .5f,  .3f,  .3f, 1);
            
    _nsga nsga_real(
            "real",
            select_solution,
            ga_real_of,
            [](const _ga_solution& solution, unsigned generation, const std::chrono::duration<double>& time_span){ 
                
                
//                return time_span.count() > 300.0 || generation > 50;
                return generation > 1;
                
            },  2,   1,  validity, .5f, .5f, .5f,  .3f,  .3f, 1);
            
    if(of == "G-G"){

        tokenIds.push_back("GAT");        
        agentsTasksAllocators.push_back(&ga_solutionAllocator);     
        
    } else if(of == "GP-G"){
        
        tokenIds.push_back("GATP");
        agentsTasksAllocators.push_back(&ga_solutionAllocator);     
        
    } else if(of == "G-E"){
        
        tokenIds.push_back("GAT");
//        agentsTasksAllocators.push_back(&ga_solutionAllocator);        
        agentsTasksAllocators.push_back(&nsga_estimative_path_collision);
        agentsTasksAllocators.push_back(&nsga_estimative_path_task_endpoint);
        agentsTasksAllocators.push_back(&nsga_estimative_path_count); 
        agentsTasksAllocators.push_back(&nsga_estimative_path_check);   
        
    } else if(of == "GP-E"){
        
        tokenIds.push_back("GATP"); 
        agentsTasksAllocators.push_back(&nsga_estimative_path_task_endpoint_p);
        agentsTasksAllocators.push_back(&nsga_estimative_path_collision_p);
        agentsTasksAllocators.push_back(&nsga_estimative_path_count_p); 
        agentsTasksAllocators.push_back(&nsga_estimative_path_check_p);   
        
    } else if(of == "G-R"){
        
        tokenIds.push_back("GAT");
        agentsTasksAllocators.push_back(&nsga_real);
        
    } else if(of == "GP-R"){
        
        tokenIds.push_back("GATP");
        agentsTasksAllocators.push_back(&nsga_real);
        
    } else if(of == "RG-R"){
        
        tokenIds.push_back("RGAT");
        agentsTasksAllocators.push_back(&nsga_real);
        
    } else if(of == "RGP-R"){
        
        tokenIds.push_back("RGATP");
        agentsTasksAllocators.push_back(&nsga_real);
        
    } else if(of == "TP"){
                
        tokenIds.push_back("TTP");
        tokenIds.push_back("BTT");
        tokenIds.push_back("TP");
        
    } else {
            
//        tokenIds.push_back("GAT");
//        tokenIds.push_back("GATP");
//        tokenIds.push_back("TP");
//        tokenIds.push_back("TTP");
//        tokenIds.push_back("BTT");
//        agentsTasksAllocators.push_back(&ga_solutionAllocator);
//        agentsTasksAllocators.push_back(&nsga_estimative_path_collision);
//        agentsTasksAllocators.push_back(&nsga_estimative_path_count);
//        agentsTasksAllocators.push_back(&nsga_estimative_path_check);
//        agentsTasksAllocators.push_back(&nsga_real);   
        
    }
        
    auto experiment = MultiSystemExperiment(
        resultFile,
        seeds,
        tokenIds,
        thresholds,
        taskFilenames,                      
        mapFilenames,                      
        agent_energy_systems,  
        agentsTasksAllocators,
        500,
        3,
        46,                               
        0);                              
           
    experiment.run();
    
    _updateTokenAlgorithms::deleteInstance();
    
    
}


/*
 * 
 */
int main(int argc, char** argv) {
    
//    char* instance = "rl_test_exec";
    char* instance = "rl_test_train";
//    char* instance = "tp_test";
    char* of = "TTP"; // * -> all obj func
    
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
    
    if(str == "test"){
        
        test(map_index, ofs, (_ga_solution::EvalType)evaltype, validity);
        
    }else if(str == "tp_test"){
        
        tp_test(map_index, ofs, (_ga_solution::EvalType)evaltype);
        
    }else if(str == "rl_test_train"){
        
        rl_test_train(map_index, ofs, (_ga_solution::EvalType)evaltype);
        
    }else if(str == "rl_test_exec"){
        
        rl_test_exec(map_index, ofs, (_ga_solution::EvalType)evaltype);
        
    }else if(str == "small"){
        
        small(map_index, ofs, (_ga_solution::EvalType)evaltype, validity);
        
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

