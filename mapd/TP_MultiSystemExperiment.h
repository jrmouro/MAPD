/* 
 * File:   TP_MultiSystemExperiment.h
 * Author: ronaldo
 *
 * Created on 31 de agosto de 2023, 04:45
 */

#ifndef TP_MULTISYSTEMEXPERIMENT_H
#define TP_MULTISYSTEMEXPERIMENT_H

#include <set>
#include "SystemExperiment.h"
#include "ThresholdTokenPass.h"
#include "TokenPass.h"
#include "BackwardTaskToken.h"

class TP_MultiSystemExperiment : public Experiment<std::string> {
public:

    TP_MultiSystemExperiment(
            const std::string& resultFilename,
            const std::vector<std::string>& tokenIds,
            const std::vector<std::pair<float, float>>&thresholds,
            const std::vector<std::string>& taskFilenames,
            const std::vector<std::string>& mapFilenames,
            const std::vector<_agent_energy_system<float>>& agent_energy_systems,
            const unsigned task_threshold,
            bool agentSortOrder = true,
            unsigned max_step = std::numeric_limits<unsigned>::max(),
            const unsigned cell_size = 0,
            const unsigned timestep = 0) :
    Experiment<std::string>("TP_MultiSystemExperiment"),
    resultFilename(resultFilename),
    thresholds(thresholds),
    mapFilenames(mapFilenames),
    taskFilenames(taskFilenames),
    tokenIds(tokenIds),
    agent_energy_systems(agent_energy_systems),
    task_threshold(task_threshold),
    agentSortOrder(agentSortOrder),
    max_step(max_step),
    cell_size(cell_size),
    timestep(timestep) { }

    TP_MultiSystemExperiment(const TP_MultiSystemExperiment& other) :
    Experiment<std::string>(other),
    resultFilename(other.resultFilename),
    thresholds(other.thresholds),
    mapFilenames(other.mapFilenames),
    taskFilenames(other.taskFilenames),
    tokenIds(other.tokenIds),
    agent_energy_systems(other.agent_energy_systems),
    task_threshold(other.task_threshold),
    agentSortOrder(other.agentSortOrder),
    max_step(other.max_step),
    cell_size(other.cell_size),
    timestep(other.timestep){ }

    virtual void run() {
        
        unsigned total = std::max<unsigned>(1, thresholds.size()) *
            mapFilenames.size() * 
            taskFilenames.size() *
            tokenIds.size() * 
            agent_energy_systems.size();
        
        unsigned count = 0;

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

                for (auto const& tokenId : tokenIds) {

                    if (tokenId == "TP") {

                        for (auto agent_energy_system : agent_energy_systems) {

                            _token* token = new TokenPass(imap->getMap(), imap->getStepMap(), agent_energy_system, task_threshold);
                            
                            runAux(
                                    ofs,
                                    *imap,
                                    *itasks,
                                    itasks->getTaskMap(),
                                    *token,
                                    mapFilename,
                                    taskFilename,
                                    "(" + std::to_string(++count) + 
                                        "/" + std::to_string(total) + 
                                        ")" + token->name() + " ;" + mapFilename + " ;" + taskFilename, 
                                    headerFlag
                                    );
                            
                            
                            delete token;

                        }

                    } if (tokenId == "BTT") {
                                                
                        for (auto threshold : thresholds) {

                            for (auto agent_energy_system : agent_energy_systems) {

                                _token* token = new BackwardTaskToken(imap->getMap(), imap->getStepMap(), agent_energy_system, threshold.first, threshold.second, task_threshold);

                                runAux(
                                    ofs,
                                    *imap,
                                    *itasks,
                                    itasks->getTaskMap(),
                                    *token,
                                    mapFilename,
                                    taskFilename,
                                    "(" + std::to_string(++count) + 
                                        "/" + std::to_string(total) + 
                                        ")" + token->name() + " ;" + mapFilename + " ;" + taskFilename, 
                                    headerFlag
                                    );
                            
                            
                                delete token;
                            
                            }

                        }


                    } else if (tokenId == "TTP") {
                        
                        for (auto threshold : thresholds) {

                            for (auto agent_energy_system : agent_energy_systems) {

                                _token* token = new ThresholdTokenPass(imap->getMap(), imap->getStepMap(), agent_energy_system, threshold.first, threshold.second, task_threshold);

                                runAux(
                                    ofs,
                                    *imap,
                                    *itasks,
                                    itasks->getTaskMap(),
                                    *token,
                                    mapFilename,
                                    taskFilename,
                                    "(" + std::to_string(++count) + 
                                        "/" + std::to_string(total) + 
                                        ")" + token->name() + " ;" + mapFilename + " ;" + taskFilename, 
                                    headerFlag
                                    );

                                delete token;

                            }
                        
                        }

                    }

                }

                delete itasks;

            }

            delete imap;

        }

        ofs.close();

    }

    virtual ~TP_MultiSystemExperiment() { }

private:
    
    const std::string& resultFilename;
    const std::vector<std::pair<float, float>>&thresholds;
    const std::vector<std::string>& tokenIds, taskFilenames, mapFilenames;
    const std::vector<_agent_energy_system<float>>& agent_energy_systems;
    const unsigned cell_size = 0, timestep = 0, task_threshold = UINT_MAX;
    const bool agentSortOrder;
    const unsigned max_step;
    
    void runAux(
        std::ofstream& ofs,         
        const InstanceMap& imap,
        const InstanceTask& itasks,
        const _taskMap& taskMap,
        _token& ptoken,
        const std::string& mapFilename,
        const std::string& taskFilename,
        const std::string& expName, 
        bool& headerFlag){
        
        SystemExperiment se(
                expName,
                taskMap,
                ptoken,
                agentSortOrder,
                max_step,
                cell_size,
                timestep);

        //                    std::cout << " - token: " << *ptoken << std::endl;
        std::cout << "System Experiment: " << std::endl;
        std::cout << " - id: " << se.id() << std::endl;
        std::cout << " - energy system: " << ptoken.getAgent_energy_system().id() << std::endl;

        std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();

        se.run();

        std::chrono::high_resolution_clock::time_point t2 = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> time_span = std::chrono::duration_cast<std::chrono::duration<double>>(t2 - t1);

        std::cout << " - makespan: " << ptoken.getCurrentStep() << std::endl;
        std::cout << " - service time: " << ptoken.serviceTime() << std::endl;
        std::cout << " - energy degradation: " << ptoken.batteryDegradation() << std::endl;
        std::cout << " - energy expenditure: " << ptoken.energyExpenditure() << std::endl;
        std::cout << " - energy charging_count: " << ptoken.energyChargingCount() << std::endl;
        std::cout << " - energy charging: " << ptoken.energyCharging() << std::endl;
        std::cout << " - pending tasks: " << ptoken.getPendingTaskAmount() << std::endl;
        std::cout << " - assigned tasks: " << ptoken.getAssignedTaskAmount() << std::endl;
        std::cout << " - running tasks: " << ptoken.getRunningTaskAmount() << std::endl;
        std::cout << " - baskward tasks: " << ptoken.getBackwardTaskAmount() << std::endl;
        std::cout << " - real finished tasks: " << ptoken.getRealFinishedTaskAmount() << std::endl;
        std::cout << " - aux finished tasks: " << ptoken.getAuxFinishedTaskAmount() << std::endl;
        std::cout << " - limbo tasks: " << ptoken.getLimboTaskAmount() << std::endl;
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

#endif /* TP_MULTISYSTEMEXPERIMENT_H */

