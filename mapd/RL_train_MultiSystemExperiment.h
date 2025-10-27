/* 
 * File:   RL_train_MultiSystemExperiment.h
 * Author: ronaldo
 *
 * Created on 31 de agosto de 2023, 04:45
 */

#ifndef RL_TRAIN_MULTISYSTEMEXPERIMENT_H
#define RL_TRAIN_MULTISYSTEMEXPERIMENT_H

#include <set>
#include <algorithm>
#include "ThresholdTokenPass.h"
#include "BackwardTaskToken.h"
#include "RL_SystemExperimentTrain.h"

class RL_train_MultiSystemExperiment : public Experiment<std::string> {
public:

    RL_train_MultiSystemExperiment(
            const std::vector<std::string>& tokenIds,
            const std::vector<std::pair<float, float>>&thresholds,
            const std::vector<std::string>& taskFilenames,
            const std::vector<std::string>& mapFilenames,
            const std::vector<_agent_energy_system<float>>& agent_energy_systems,
            const unsigned task_threshold,
            const unsigned cell_size,
            const unsigned timestep,
            const int seed ,
            const std::string policy_file,
            const _state_action_functions& state_action_functions,
            const _reward& reward_function,
            const unsigned ql_nof_step,
            const unsigned ql_nof_episode,
            const float ql_alfa = .3f, 
            const float ql_epison = .8f, 
            const float ql_epison_dec = .001f, 
            const float ql_epison_min = .1f, 
            const float ql_gamma = .2f,
            const std::function<void(int, const _rl_agent&, const _q_table&)>& train_callback = [](int episode, const _rl_agent& agent, const _q_table&){
        
                std::cout << "train episode: " << episode << std::endl;

                _system_rl_agent* sa = (_system_rl_agent*)&agent;


                std::cout << " - AssignedTask: " << sa->getToken().getAssignedTaskAmount() << std::endl;
                std::cout << " - RunningTask: " << sa->getToken().getRunningTaskAmount() << std::endl;
                std::cout << " - FinishedTask: " << sa->getToken().getRealFinishedTaskAmount() << std::endl;
                std::cout << " - PendingTask: " << sa->getToken().getPendingTaskAmount() << std::endl;
                std::cout << " - BackwardTask: " << sa->getToken().getBackwardTaskAmount() << std::endl;
                std::cout << " - energyExpenditure: " << sa->getToken().energyExpenditure() << std::endl;
                std::cout << " - energyCharging: " << sa->getToken().energyCharging() << std::endl;
                std::cout << " - makespan: " << sa->getToken().getCurrentStep() << std::endl;



            },
            const std::function<void(int, const _rl_agent&, const _q_table&)>& exec_callback = [](int, const _rl_agent&, const _q_table&){}, 
            const unsigned agent_nof_steps = 1) :
                Experiment<std::string>("RL_train_MultiSystemExperiment"),
                thresholds(thresholds),
                mapFilenames(mapFilenames),
                taskFilenames(taskFilenames),
                tokenIds(tokenIds),
                agent_energy_systems(agent_energy_systems),
                task_threshold(task_threshold),
                cell_size(cell_size),
                timestep(timestep),
                policy_file(policy_file),
                seed(seed),
                state_action_functions(state_action_functions),
                reward_function(reward_function),   
                ql_alfa(ql_alfa), 
                ql_epison(ql_epison),
                ql_epison_dec(ql_epison_dec),
                ql_epison_min(ql_epison_min),
                ql_gamma(ql_gamma), 
                ql_nof_step(ql_nof_step),
                ql_nof_episode(ql_nof_episode),
                train_callback(train_callback),
                agent_nof_steps(agent_nof_steps){ }

    virtual void run() {
        
        std::default_random_engine generator_seed (seed);
        std::uniform_int_distribution<int> distribution_seed(
            std::numeric_limits<int>::min(), 
            std::numeric_limits<int>::max());
        
        unsigned total = std::max<unsigned>(1, thresholds.size()) *
            mapFilenames.size() * 
            taskFilenames.size() *
            tokenIds.size() * 
            agent_energy_systems.size();
        
        unsigned count = 0;
        
        _q_table* policy = nullptr;
        
        load_q_table(policy_file, &policy); 
        
        if(policy == nullptr){
            
            policy = new _q_table(
                state_action_functions.nof_states(), 
                state_action_functions.nof_actions(), 
                .0f);
            
        }
        
        bool headerFlag = true;

        for (auto const& mapFilename : mapFilenames) {

            auto imap = InstanceMap::load(mapFilename, 10);

            for (auto const& taskFilename : taskFilenames) {

                imap->resetTaskEndpoint();

                auto itasks = InstanceTask::load(taskFilename, [imap](unsigned id) {

                    return *imap->getMap().getNoBotEndPointById(id);

                });

                itasks->getTaskMap().listTasks([imap](unsigned step, const _task & task) {
                    imap->setTaskEndpoint(task.getPickup().GetRow(), task.getPickup().GetColunm());
                    imap->setTaskEndpoint(task.getDelivery().GetRow(), task.getDelivery().GetColunm());
//                    std::cout << task << std::endl;
                    return false;
                });


                std::vector<ThresholdTokenPass*> ptokens;       

                for (auto const& tokenId : tokenIds) {

                    if (tokenId == "BTT") {
                                                
                        for (auto threshold : thresholds) {

                            for (auto agent_energy_system : agent_energy_systems) {

                                TokenPass* token  = new BackwardTaskToken(imap->getMap(), imap->getStepMap(), agent_energy_system, threshold.first, threshold.second, task_threshold);

                                runAux(
                                    *policy,
                                    itasks->getTaskMap(),
                                    *token,
                                    "(" + std::to_string(++count) + 
                                        "/" + std::to_string(total) + 
                                        ")" + token->id() + 
                                        " ;" + mapFilename + 
                                        " ;" + taskFilename,
                                        distribution_seed(generator_seed)
                                    );
                                
                                delete token;
                                
                            }

                        }


                    } else if (tokenId == "TTP") {

                        for (auto threshold : thresholds) {

                            for (auto agent_energy_system : agent_energy_systems) {

                                TokenPass* token  = new ThresholdTokenPass(imap->getMap(), imap->getStepMap(), agent_energy_system, threshold.first, threshold.second, task_threshold);

                                runAux(
                                    *policy,
                                    itasks->getTaskMap(),
                                    *token,
                                    "(" + std::to_string(++count) + 
                                        "/" + std::to_string(total) + 
                                        ")" + token->id() + 
                                        " ;" + mapFilename + 
                                        " ;" + taskFilename,
                                        distribution_seed(generator_seed)
                                    );
                                                               
                                delete token;
                                
                            }

                        }

                    }else if (tokenId == "TP") {

                        for (auto agent_energy_system : agent_energy_systems) {

                            TokenPass* token  = new TokenPass(imap->getMap(), imap->getStepMap(), agent_energy_system, task_threshold);

                            runAux(
                                *policy,
                                itasks->getTaskMap(),
                                *token,
                                "(" + std::to_string(++count) + 
                                    "/" + std::to_string(total) + 
                                    ")" + token->id() + 
                                    " ;" + mapFilename + 
                                    " ;" + taskFilename,
                                    distribution_seed(generator_seed)
                                );

                            delete token;

                        }

                    }

                }

                delete itasks;

            }

            delete imap;

        }
        
        _q_table* policy_aux = nullptr;
        
        load_q_table(policy_file, &policy_aux); 
        
        if(policy_aux != nullptr){
            
            policy->joint(*policy_aux);
            delete policy_aux;
            
        }
        
        save_q_table(*policy, policy_file);
        
        delete policy;

    }

    virtual ~RL_train_MultiSystemExperiment() { }

private:
    
    const int seed;
    const std::vector<std::pair<float, float>>&thresholds;
    const std::vector<std::string>& tokenIds, taskFilenames, mapFilenames;
    const std::vector<_agent_energy_system<float>>& agent_energy_systems;
    const unsigned cell_size = 0, timestep = 0, task_threshold = UINT_MAX;
    
    const std::string policy_file;
    const _state_action_functions& state_action_functions;
    const _reward& reward_function;
    const float ql_alfa; 
    const float ql_epison; 
    const float ql_epison_dec; 
    const float ql_epison_min; 
    const float ql_gamma;
    const unsigned ql_nof_step;
    const unsigned ql_nof_episode;
    const unsigned agent_nof_steps;
    
    
    const std::function<void(int, const _rl_agent&, const _q_table&)>& train_callback;
    
    void runAux(
        _q_table& policy,       
        const _taskMap& taskMap,
        TokenPass& ptoken,
        const std::string& expName, 
        int seed){
        
        RL_SystemExperimentTrain RLST(
                        expName,
                        policy,
                        seed,
                        taskMap,
                        ptoken,
                        state_action_functions,
                        reward_function,            
                        ql_nof_step,
                        ql_nof_episode,
                        ql_alfa,
                        ql_epison,
                        ql_epison_dec,
                        ql_epison_min,
                        ql_gamma,
                        train_callback,
                        agent_nof_steps);

                    std::cout << "Reinforcement Learning Train System Experiment: " << std::endl;
                    std::cout << " - id: " << expName << std::endl;
                    if(dynamic_cast<ThresholdTokenPass*>(&ptoken)){
                        std::cout << " - pickup threshold: " << ((ThresholdTokenPass&)ptoken).getPickup_threshold() << std::endl;
                        std::cout << " - pickup threshold: " << ((ThresholdTokenPass&)ptoken).getDelivery_threshold() << std::endl;                    
                    }
//                    std::cout << " - energy system: " << ptoken.getAgent_energy_system().id() << std::endl;

                    std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();

                    RLST.run();

                    std::chrono::high_resolution_clock::time_point t2 = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double> time_span = std::chrono::duration_cast<std::chrono::duration<double>>(t2 - t1);

                    
                    std::cout << " - duration: " << time_span.count() << " seconds." << std::endl << std::endl;
        
    }

};

#endif /* RL_MULTISYSTEMEXPERIMENT_H */

