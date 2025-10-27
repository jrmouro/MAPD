/* 
 * File:   RL_exec_MultiSystemExperiment.h
 * Author: ronaldo
 *
 * Created on 31 de agosto de 2023, 04:45
 */

#ifndef RL_EXEC_MULTISYSTEMEXPERIMENT_H
#define RL_EXEC_MULTISYSTEMEXPERIMENT_H

#include <set>
#include "ThresholdTokenPass.h"
#include "BackwardTaskToken.h"
#include "RL_SystemExperimentExec.h"

class RL_exec_MultiSystemExperiment : public Experiment<std::string> {
public:

    RL_exec_MultiSystemExperiment(
            const std::string& resultFilename,
            const std::vector<std::string>& tokenIds,
            const std::vector<std::pair<float, float>>&thresholds,
            const std::vector<std::string>& taskFilenames,
            const std::vector<std::string>& mapFilenames,
            const std::vector<_agent_energy_system<float>>& agent_energy_systems,
            const unsigned task_threshold,
            const unsigned cell_size,
            const unsigned timestep,
            const std::string policy_file,
            const _state_action_functions& state_action_functions,
            const _reward& reward_function,
            const unsigned ql_nof_step,
//            const float ql_alfa = .3f, 
//            const float ql_epison = .8f, 
//            const float ql_gamma = .2f,
            const unsigned agent_nof_steps = 1) :
                Experiment<std::string>("RL_exec_MultiSystemExperiment"),
                resultFilename(resultFilename),
                thresholds(thresholds),
                mapFilenames(mapFilenames),
                taskFilenames(taskFilenames),
                tokenIds(tokenIds),
                agent_energy_systems(agent_energy_systems),
                task_threshold(task_threshold),
                cell_size(cell_size),
                timestep(timestep),
                policy_file(policy_file),
                state_action_functions(state_action_functions),
                reward_function(reward_function),   
//                ql_alfa(ql_alfa), 
//                ql_epison(ql_epison), 
//                ql_gamma(ql_gamma), 
                ql_nof_step(ql_nof_step),
                agent_nof_steps(agent_nof_steps){ }


    virtual void run() {
        
        unsigned total = std::max<unsigned>(1, thresholds.size()) *
            mapFilenames.size() * 
            taskFilenames.size() *
            tokenIds.size() * 
            agent_energy_systems.size();
        
        unsigned count = 0;
        
        _q_table* policy = nullptr;
            
        if(!load_q_table(policy_file, &policy)){
            
            try {
                std::ostringstream stream;
                stream << "policy file not found: " + policy_file;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }

        bool headerFlag = true;

        std::ofstream ofs(resultFilename, std::ofstream::out);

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
                    return false;
                });
                
                std::vector<ThresholdTokenPass*> ptokens;       

                for (auto const& tokenId : tokenIds) {

                    if (tokenId == "BTT") {
                                                
                        for (auto threshold : thresholds) {

                            for (auto agent_energy_system : agent_energy_systems) {

                                TokenPass* token = new BackwardTaskToken(imap->getMap(), imap->getStepMap(), agent_energy_system, threshold.first, threshold.second, task_threshold);

                                runAux(
                                    *policy,
                                    ofs,
                                    *imap,
                                    *itasks,
                                    itasks->getTaskMap(),
                                    *token,
                                    mapFilename,
                                    taskFilename,
                                    "(" + std::to_string(++count) + 
                                        "/" + std::to_string(total) + 
                                        ")" + token->id() + 
                                        " ;" + mapFilename + 
                                        " ;" + taskFilename, 
                                    headerFlag
                                    );
                                
                                delete token;
                                
                            }

                        }


                    } else if (tokenId == "TTP") {

                        for (auto threshold : thresholds) {

                            for (auto agent_energy_system : agent_energy_systems) {

                                TokenPass* token = new ThresholdTokenPass(imap->getMap(), imap->getStepMap(), agent_energy_system, threshold.first, threshold.second, task_threshold);

                                runAux(
                                    *policy,
                                    ofs,
                                    *imap,
                                    *itasks,
                                    itasks->getTaskMap(),
                                    *token,
                                    mapFilename,
                                    taskFilename,
                                    "(" + std::to_string(++count) + 
                                        "/" + std::to_string(total) + 
                                        ")" + token->id() + 
                                        " ;" + mapFilename + 
                                        " ;" + taskFilename,
                                    headerFlag
                                    );
                                
                                delete token;
                                
                            }

                        }

                    } else if (tokenId == "TP") {

                        for (auto agent_energy_system : agent_energy_systems) {

                            TokenPass* token = new TokenPass(imap->getMap(), imap->getStepMap(), agent_energy_system, task_threshold);

                            runAux(
                                *policy,
                                ofs,
                                *imap,
                                *itasks,
                                itasks->getTaskMap(),
                                *token,
                                mapFilename,
                                taskFilename,
                                "(" + std::to_string(++count) + 
                                    "/" + std::to_string(total) + 
                                    ")" + token->id() + 
                                    " ;" + mapFilename + 
                                    " ;" + taskFilename, 
                                headerFlag
                                );

                            delete token;

                        }

                    }

                }


                delete itasks;

            }

            delete imap;

        }

        ofs.close();
        
        delete policy;

    }

    virtual ~RL_exec_MultiSystemExperiment() { }

private:
    
    const std::string& resultFilename;
    const std::vector<std::pair<float, float>>&thresholds;
    const std::vector<std::string>& tokenIds, taskFilenames, mapFilenames;
    const std::vector<_agent_energy_system<float>>& agent_energy_systems;
    const unsigned cell_size = 0, timestep = 0, task_threshold = UINT_MAX;
    
    const std::string policy_file;
    const _state_action_functions& state_action_functions;
    const _reward& reward_function;
//    const float ql_alfa; 
//    const float ql_epison; 
//    const float ql_gamma;
    const unsigned ql_nof_step;
    const unsigned agent_nof_steps; 
    
    
    void runAux(
        const _q_table& policy,
        std::ofstream& ofs,         
        const InstanceMap& imap,
        const InstanceTask& itasks,
        const _taskMap& taskMap,
        TokenPass& ptoken,
        const std::string& mapFilename,
        const std::string& taskFilename,
        const std::string& expName, 
        bool& headerFlag){
        
        RL_SystemExperimentExec RLSE(
                        expName,
                        policy,
                        itasks.getTaskMap(),
                        ptoken,
                        state_action_functions,
                        reward_function,            
                        ql_nof_step,
//                        ql_alfa,
//                        ql_epison,
//                        ql_gamma,
                        agent_nof_steps
                        );

        
                    std::cout << "Reinforcement Learning System Experiment: " << std::endl;
                    std::cout << " - id: " << RLSE.id() << std::endl;
//                    std::cout << " - energy system: " << ptoken.getAgent_energy_system().id() << std::endl;;
                    std::cout << " - token id: " << ptoken.id() << std::endl;

                    std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();

                    RLSE.run();

                    std::chrono::high_resolution_clock::time_point t2 = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double> time_span = std::chrono::duration_cast<std::chrono::duration<double>>(t2 - t1);
                    std::cout << " - task threshold: " << ptoken.getTask_threshold() << std::endl;
                    
                    if(dynamic_cast<ThresholdTokenPass*>(&ptoken)){
                        std::cout << " - pickup threshold: " << ((ThresholdTokenPass&)ptoken).getPickup_threshold() << std::endl;
                        std::cout << " - pickup threshold: " << ((ThresholdTokenPass&)ptoken).getDelivery_threshold() << std::endl;                    
                    }
                    
                    std::cout << " - makespan: " << ptoken.getCurrentStep() << std::endl;
                    std::cout << " - energy expenditure: " << ptoken.energyExpenditure() << std::endl;                    
                    std::cout << " - energy charging: " << ptoken.energyCharging() << std::endl;
                    std::cout << " - pending tasks: " << ptoken.getPendingTaskAmount() << std::endl;
                    std::cout << " - assigned tasks: " << ptoken.getAssignedTaskAmount() << std::endl;
                    std::cout << " - running tasks: " << ptoken.getRunningTaskAmount() << std::endl;
                    std::cout << " - baskward tasks: " << ptoken.getBackwardTaskAmount() << std::endl;
                    std::cout << " - finished tasks: " << ptoken.getRealFinishedTaskAmount() << std::endl;
                    std::cout << " - dead agents: " << ptoken.nof_dead_agents() << " / " << ptoken.getMap().getNumBots() << std::endl;
                    std::cout << " - duration: " << time_span.count() << " seconds." << std::endl << std::endl;
                    //                    std::cout << " - report: " << std::endl << se.getToken().getReportTaskMap() <<  std::endl << std::endl;
                    //                    std::cout << " - token: " << *ptoken << std::endl;

                    if (headerFlag) {

                        headerFlag = false;

                        Writable::strWrite(imap, ofs, "mapFilename", true);
                        Writable::strWrite(imap, ofs, "taskFilename", true);
                        imap.writeHeader(ofs);
                        Writable::sepWrite(imap, ofs);
                        itasks.writeHeader(ofs);
                        Writable::sepWrite(imap, ofs);
                        ptoken.writeHeader(ofs);
                        Writable::sepWrite(imap, ofs);
                        Writable::strWrite(imap, ofs, "time(s)", true);
                        Writable::endlWrite(imap, ofs);

                    }

                    Writable::strWrite(imap, ofs, mapFilename, true);
                    Writable::strWrite(imap, ofs, taskFilename, true);
                    imap.writeRow(ofs);
                    Writable::sepWrite(imap, ofs);
                    itasks.writeRow(ofs);
                    Writable::sepWrite(imap, ofs);
                    ptoken.writeRow(ofs);
                    Writable::sepWrite(imap, ofs);
                    Writable::strWrite(imap, ofs, std::to_string(time_span.count()), true);
                    Writable::endlWrite(imap, ofs);
        
    }
        

};

#endif /* RL_MULTISYSTEMEXPERIMENT_H */

