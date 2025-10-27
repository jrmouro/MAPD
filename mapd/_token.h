/* 
 * File:   _token.h
 * Author: ronaldo
 *
 * Created on 15 de agosto de 2023, 00:01
 */
#ifndef _TOKEN_H
#define _TOKEN_H

#include <vector>
#include <map>
#include <unordered_set>
#include <iostream>
#include "Writable.h"
#include "_map.h"
#include "ReportTask.h"
#include "MapdException.h"
#include "_manhattanAlgorithm.h"
#include "_endpointsPathAlgorithm.h"
#include "_stepAstarAlgorithm.h"
#include "_agent.h"
#include "ReportTaskMap.h"

#include "_selectInfo.h"

class _agent;
class _updateTokenAlgorithms;
class _token : public Identifiable<std::string>, public Drawable, public Writable{
public:
    
    enum TokenUpdateType{
        task,
        charging_task,
        rest,
        charging_rest,
        trivial,
        none
    };
    
     _token(
            const _map& map, 
            const _stepMap& stepMap,
            const _agent_energy_system<float>& agent_energy_system):
                    map(map),
                    stepMap(stepMap),
                    agent_energy_system(agent_energy_system),
                    nonTaskDeliveryEndpoints(),
                    taskEndpoints(){
        
        map.listEndpoints([this, &map](const _site& endpoint){
            
            nonTaskDeliveryEndpoints.insert(std::pair<unsigned, _site>(
                endpoint.linearIndex(map.getColumn_size()), 
                endpoint));
            
            return false;
        });
        
        map.listBotsEndPoints([this, &agent_energy_system](unsigned botId, const _site& endpoint){
            
            agents.insert(
                std::pair<unsigned, _agent>(
                    botId, 
                    _agent(
                        botId, 
                        _stepSite(0, endpoint.GetRow(), endpoint.GetColunm()), 
                        agent_energy_system)));
            
            return false;
            
        });
    
    }            
    
    _token(const _token& other) :
    agentSortOrder(other.agentSortOrder),
    currentStep(other.currentStep), 
    realTaskCount(other.realTaskCount),
    new_task_ids(other.new_task_ids), 
    map(other.map), stepMap(other.stepMap), 
    agent_energy_system(other.agent_energy_system), 
    nonTaskDeliveryEndpoints(other.nonTaskDeliveryEndpoints), 
    taskEndpoints(other.taskEndpoints), 
    backwardTasks(other.backwardTasks), agents(other.agents), _serviceTime(other._serviceTime),
    pendingTasks(other.pendingTasks), assignedTasks(other.assignedTasks), 
    runningTasks(other.runningTasks), realFinishedTasks(other.realFinishedTasks),
    limboTasks(other.limboTasks),
    auxFinishedTasks(other.auxFinishedTasks),
    assignTaskAgent(other.assignTaskAgent)
//    reportTaskMap(other.reportTaskMap) 
    { }
    
    virtual _token* getClone() const = 0;
     
    virtual ~_token(){} 
    
    
    
    virtual void writeHeader(std::ostream& fs) const {
        Writable::strWrite(*this, fs, "token_id", true); 
        Writable::strWrite(*this, fs, "token_name", true); 
        Writable::strWrite(*this, fs, "current_step", true);
        Writable::strWrite(*this, fs, "service_time", true);
        Writable::strWrite(*this, fs, "energy_system_id", true);
        Writable::strWrite(*this, fs, "energy_current", true);
        Writable::strWrite(*this, fs, "energy_charging", true);
        Writable::strWrite(*this, fs, "energy_expenditure", true);
        Writable::strWrite(*this, fs, "energy_degradation", true);
        Writable::strWrite(*this, fs, "energy_charging_count", true);
        Writable::strWrite(*this, fs, "pending_tasks", true);
        Writable::strWrite(*this, fs, "assigned_tasks", true);
        Writable::strWrite(*this, fs, "running_tasks", true);
        Writable::strWrite(*this, fs, "real_finished_tasks", true);
        Writable::strWrite(*this, fs, "aux_finished_tasks", true);
        Writable::strWrite(*this, fs, "limbo_Tasks", false);
    }   
    
    virtual void writeRow(std::ostream& fs) const {
        Writable::strWrite(*this, fs, id(), true); 
        Writable::strWrite(*this, fs, name(), true); 
        Writable::uintWrite(*this, fs, currentStep, true);
        Writable::floatWrite(*this, fs, serviceTime(), true);
        Writable::strWrite(*this, fs, agent_energy_system.id(), true);
        Writable::floatWrite(*this, fs, currentEnergy(), true);
        Writable::floatWrite(*this, fs, energyCharging(), true);
        Writable::floatWrite(*this, fs, energyExpenditure(), true);
        Writable::floatWrite(*this, fs, batteryDegradation(), true);
        Writable::uintWrite(*this, fs, energyChargingCount(), true);
        Writable::uintWrite(*this, fs, pendingTasks.size(), true);
        Writable::uintWrite(*this, fs, assignedTasks.size(), true);
        Writable::uintWrite(*this, fs, runningTasks.size(), true);
        Writable::uintWrite(*this, fs, realFinishedTasks.size(), true);        
        Writable::uintWrite(*this, fs, auxFinishedTasks.size(), true);
        Writable::uintWrite(*this, fs, limboTasks.size(), false);
    }
        
    virtual std::string id() const = 0;
    virtual std::string name() const = 0;
    
//    virtual std::string name() const {
//        return agent_energy_system.id();
//    }
        
    unsigned nof_pendingTasks() const {
        return pendingTasks.size();
    }
    
    unsigned nof_assignedTasks() const {
        return assignedTasks.size();
    }
    
    unsigned nof_runningTasks() const {
        return runningTasks.size();
    }
    
    unsigned nof_finishedTasks() const {
        return realFinishedTasks.size();
    }
    
    unsigned nof_limboTasks() const {
        return limboTasks.size();
    }
    
    bool isChargingSite(const _agent& agent)const{
        
        return isChargingSite(agent.currentSite());
        
    }
    
    bool isChargingSite(const _site& site)const{
        
        return map.getTypeOfSite(site) == _map::TypeOfSite::bot;
        
    }
        
    void assignTask(int taskId, int agentId){
        
        std::map<int, _task>::const_iterator it = pendingTasks.find(taskId);
        
        if(it != pendingTasks.end()){
            
            std::map<int, _agent>::iterator it2 = agents.find(agentId);
            
            if(it2 != agents.end()){
            
                assignTaskAgent.insert(std::pair<int, int>(taskId, agentId));
                assignedTasks.insert(std::pair<int, _task>(taskId, it->second));

                pendingTasks.erase(it);
            
            } else {                
                
                try {
                    std::ostringstream stream;
                    stream << "agent id not found: " << agentId;
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                }
                
            }
            
        } else {
            
            try {
                std::ostringstream stream;
                stream << "pending task id not found: " << taskId;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
    }
    
    void assignTaskSwap(int taskId, int agentId, const _stepPath& path){
        
        std::map<int, _task>::const_iterator it = pendingTasks.find(taskId);
        
        if(it != pendingTasks.end()){
            
            std::map<int, _agent>::iterator it2 = agents.find(agentId);
            
            if(it2 != agents.end()){
            
                assignTaskAgent.insert(std::pair<int, int>(taskId, agentId));
                assignedTasks.insert(std::pair<int, _task>(taskId, it->second));

                it2->second.assignTaskSwap(it->second, path);
                
                stepMap.setMoving(path, agentId);
                
                pendingTasks.erase(it);
            
            } else {                
                
                try {
                    std::ostringstream stream;
                    stream << "agent id not found: " << agentId;
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                }
                
            }
            
        } else {
            
            try {
                std::ostringstream stream;
                stream << "pending task id not found: " << taskId;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
    }
        
    void unassignTaskSwap(int taskId, int agentId){
        
        std::map<int, _task>::const_iterator it = assignedTasks.find(taskId);
        
        if(it != assignedTasks.end()){
            
            std::map<int, _agent>::iterator it2 = agents.find(agentId);
            
            if(it2 != agents.end()){                           
                                
                stepMap.deleteMoving(it2->second.currentPath(), agentId);
                
                it2->second.unassignTaskSwap(it->second);
                
                pendingTasks.insert(std::pair<int, _task>(taskId, it->second));
                            
                assignTaskAgent.erase(taskId);                
                assignedTasks.erase(taskId);
                
            } else {                
                
                try {
                    std::ostringstream stream;
                    stream << "agent id not found: " << agentId;
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                }
                
            }
            
        } else {
            
            try {
                std::ostringstream stream;
                stream << "assigned task id not found: " << taskId;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
    }
    
    void runTask(const _task& task){
        
        std::map<int, _task>::const_iterator it = assignedTasks.find(task.id());
        
        if(it != assignedTasks.end()){
            
            runningTasks.insert(std::pair<int, _task>(task.id(), it->second));
            
            assignedTasks.erase(it);
            
        } else {
            
            try {
                std::ostringstream stream;
                stream << "assigned task not found: " << task;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
    }
    
    void limboTask(const _task& task){
                            
        std::map<int, _task>::const_iterator it = pendingTasks.find(task.id());

        if(it != pendingTasks.end()){

            std::map<int, _task>::const_iterator it2 = limboTasks.find(task.id());

            if(it2 == limboTasks.cend()){

                if(task.id() > -1){

                    limboTasks.insert(std::pair<int, _task>(task.id(), it->second));

                }

                pendingTasks.erase(it);

            }

        } else {

            try {
                std::ostringstream stream;
                stream << "pending task not found: " << task;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }
        
    }
    
    float serviceTime() const {
        unsigned ret = 0, count = 0;
        
        for(auto const& taskTime: _serviceTime){
            if(taskTime.second.first){
                ret += taskTime.second.second;
                count++;
            }
        }
        
        if(count)
            return (float)ret / (float)count;
        
        return .0f;
    }
    
    void finishTask(const _task& task){
        
        std::map<int, _task>::const_iterator it = runningTasks.find(task.id());
        
        if(it != runningTasks.end()){
            
            if(task.id() < 0){
                
                auxFinishedTasks.insert(std::pair<int, _task>(task.id(), it->second));
                
                std::map<int, _task>::const_iterator it2 = limboTasks.find(task.concernTaskId());
                
                if(it2 != limboTasks.end()){
                    
                    const _task& concern = it2->second;
                    
                    if(concern.getDelivery().match(task.getDelivery())){
                        
                        realFinishedTasks.insert(std::pair<int, _task>(task.concernTaskId(), it2->second));
                        limboTasks.erase(it2);
                        
                        std::map<int, std::pair<bool,unsigned>>::iterator it3 = _serviceTime.find(task.concernTaskId());
                
                        if(it3 != _serviceTime.end()){

                            it3->second.first = true;
                            it3->second.second = currentStep - it3->second.second;

                        } else {
                            
                            try {
                                std::ostringstream stream;
                                stream << "task not found: " << task;
                                MAPD_EXCEPTION(stream.str());
                            } catch (std::exception& e) {
                                std::cout << e.what() << std::endl;
                                std::abort();
                            }
                            
                        }
                        
                    }
                    
                } else {
                            
                    try {
                        std::ostringstream stream;
                        stream << "limbo task not found: " << task;
                        MAPD_EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;
                        std::abort();
                    }

                }
                
            } else {
            
                realFinishedTasks.insert(std::pair<int, _task>(task.id(), it->second));
                
                std::map<int, std::pair<bool, unsigned>>::iterator it3 = _serviceTime.find(task.id());
                
                if(it3 != _serviceTime.end()){
                    
                    it3->second.first = true;                    
                    it3->second.second = currentStep - it3->second.second;
                    
                } else {
                    
                    try {
                        std::ostringstream stream;
                        stream << "task not found: " << task;
                        MAPD_EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;
                        std::abort();
                    }
                }
                

            }
            
            runningTasks.erase(it);
            
        } else {
            
            try {
                std::ostringstream stream;
                stream << "running task not found: " << task;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
    }
    
    void setMoving(const _agent& agent, const _stepPath& path);
    void setMoving(int agentId, const _stepPath& path);
    void setMovingSwap(int agentId, const _stepPath& path);
    
    void deleteAgentMoving(const _agent& agent);
    
    const _stepMap& getStepMap() const {
        return stepMap;
    }

    const _map& getMap() const {
        return map;
    }
    
    const _endpointsPathAlgorithm* getEndpointsPathAlgorithm() const {
        return map.getEndpointsPathAlgorithm();
    }
    
    bool anyBackwardTask()const{
        return !backwardTasks.empty();
    }
    
    bool anyPendingTask()const{
        return !pendingTasks.empty();
    }
    
    bool anyAssignedTask()const{
        return !assignedTasks.empty();
    }
    
    bool anyRunningTask()const{
        return !runningTasks.empty();
    }
    
    bool anyLimboTask()const{
        return !limboTasks.empty();
    }
    
    unsigned nofFreeAgents()const;
    unsigned nofChargingAgents()const;
    unsigned nofCriticalEnergyAgents()const;
        
    void listAgents(const std::function<bool(_agent&)> function);
    
    void listAgentsSortByPickupSiteCentroid(const std::function<bool(_agent&)> function);
    
    void listAgentsSortBySite(const _site& site, const std::function<bool(_agent&)> function);
    
    void listConstAgents(const std::function<bool(const _agent&) > function) const;
    
    void listEndpoints(const std::function<bool(const _site&)>& function) const{
        
        map.listEndpoints(function);
        
    }
    
    void listChargingEndpoints(const std::function<bool(const _site&)>& function) const{
        
        map.listBotsEndPoints(function);
        
    }
    
    void listAuxFinishedTasks(const std::function<bool(const _task&)> function)const{
        
        for (auto const& taskPair : auxFinishedTasks) {
            
            if(function(taskPair.second))return;

        }

    }
    void listRealFinishedTasks(const std::function<bool(const _task&)> function)const{
        
        for (auto const& taskPair : realFinishedTasks) {
            
            if(function(taskPair.second))return;

        }

    }
    
    void listPendingTasks(const std::function<bool(const _task&)> function)const{
        
        for (auto const& taskPair : pendingTasks) {
            
            if(function(taskPair.second))return;

        }

    }
    
    void listAssignedTasks(const std::function<bool(const _task&)> function)const{
        
        for (auto const& taskPair : assignedTasks) {
            
            if(function(taskPair.second))return;

        }

    }
    
    void listAllRealTasks(const std::function<bool(const _task&)> function)const{
        
        for (auto const& taskPair : pendingTasks) {
            
            if(taskPair.second.id() > 0 && function(taskPair.second))return;

        }
        
        for (auto const& taskPair : assignedTasks) {
            
            if(taskPair.second.id() > 0 && function(taskPair.second))return;

        }
        
        for (auto const& taskPair : runningTasks) {
            
            if(taskPair.second.id() > 0 && function(taskPair.second))return;

        }
        
        for (auto const& taskPair : realFinishedTasks) {
            
            if(taskPair.second.id() > 0 && function(taskPair.second))return;

        }

    }
    
    unsigned countAllRealTasks() const {
        
        unsigned ret = 0;
        
        this->listAllRealTasks([&ret](const _task& t){
            ret ++;
            return false;
        });
        
        return ret;
        
    }
    
    void listNoRunningYetTasks(const std::function<bool(const _task&)> function)const{
        
        for (auto const& taskPair : pendingTasks) {
            
            if(function(taskPair.second))return;

        }
        
        for (auto const& taskPair : assignedTasks) {
            
            if(function(taskPair.second))return;

        }

    }
    
    void listTaskDeliveryEndpoints(const std::function<bool(const _site&)> function)const{
        
        for (auto const& pendpoint : taskEndpoints) {
            
            if(function(pendpoint.second))return;

        }

    }
    
    void listFreeDeliveryPendingEndpoints(const std::function<bool(const _site&)> function)const{
        
        listEndpoints([this, &function](const _site& site){            
            
            bool flag = true;
            
            listPendingTasks([&flag, &site](const _task& task){
                
                if(task.getDelivery().match(site)){
                    flag = false;
                    return true;
                }
                
                return false;
                
            });
            
            if(flag){
            
                for(auto const& taskPair: backwardTasks){

                    if(flag){
                    
                        for(auto const& task: taskPair.second){

                            if(site.match(task.getDelivery())) {

                                flag = false;
                                break;

                            }

                        }
                    
                    } else {
                        
                        break;
                        
                    }

                }
            
            }
            
            if(flag){
                
                return function(site);
                
            }
            
            return false;
            
        });
        
//        for (auto const& pendpoint : nonTaskDeliveryEndpoints) {
//            
//            if(function(pendpoint.second))return;
//
//        }

    }
    
    void listNonTaskDeliveryEndpoints(const std::function<bool(const _site&)> function)const{
        
        for (auto const& pendpoint : nonTaskDeliveryEndpoints) {
            
            if(function(pendpoint.second))return;

        }

    }
    
    bool isTaskPendingDeliveryEndpoint(const _site& site) const {
        
        for(auto const& taskPair: pendingTasks){
            
            if(site.match(taskPair.second.getDelivery())
                    /*||site.match(taskPair.second.getPickup())*/) return true;
            
        }
        
        return false;
        
    }
    
    bool isTaskFuturePendingDeliveryEndpoint(const _site& site) const {
        
        for(auto const& taskPair: backwardTasks){
            
            for(auto const& task: taskPair.second){
                
                if(site.match(task.getDelivery()) /*|| site.match(task.getPickup())*/) return true;
                
            }
            
        }
        
        return false;
        
    }
    
    bool isChargingEndpoint(const _site& site) const {
        
        std::map<unsigned, _site>::const_iterator it = taskEndpoints.find(site.linearIndex(map.getColumn_size()));
        
        return it != taskEndpoints.cend();
        
    }
    
    bool isTaskEndpoint(const _site& site) const {
        
        std::map<unsigned, _site>::const_iterator it = taskEndpoints.find(site.linearIndex(map.getColumn_size()));
        
        return it != taskEndpoints.cend();
        
    }
    
    bool isNonTaskDeliveryEndpoint(const _site& site)const{
        
        std::map<unsigned, _site>::const_iterator it = nonTaskDeliveryEndpoints.find(site.linearIndex(map.getColumn_size()));
        
        return it != nonTaskDeliveryEndpoints.cend();
        
    }
       
    unsigned getCurrentStep() const {
        return currentStep;
    }
    
//    void reportTaskUpdate(const _agent& agent, const _task& task, ReportTask::PathType pathType, const _stepPath& path){
//        
//        reportTaskMap.reportTaskUpdate(agent, task, pathType, path);
//        
//    }
    
    float currentEnergy()const;    
    float energyExpenditure()const;
    float batteryDegradation()const;
    unsigned energyChargingCount() const;
    float energyCharging()const;
    float energyResidue()const;
    
    unsigned getRunningTaskAmount()const{
        return runningTasks.size();
    }
    
    unsigned getLimboTaskAmount()const{
        return limboTasks.size();
    }
    
    unsigned getAssignedTaskAmount()const{
        return assignedTasks.size();
    }
    
    unsigned getBackwardTaskAmount()const{
        
        unsigned count = 0;
        
        for (auto elem : backwardTasks) {

            count += elem.second.size();
            
        }
        
        return count;
        
    }
    
    unsigned getPendingTaskAmount()const{
        return pendingTasks.size();
    }
    
    virtual unsigned getRealFinishedTaskAmount()const{
        return realFinishedTasks.size();
    }
    
    virtual unsigned getAuxFinishedTaskAmount()const{
        return auxFinishedTasks.size();
    }
    
    
    
    friend std::ostream& operator<<(std::ostream& os, const _token& obj) {
        
        os << "current step: " << obj.currentStep << std::endl;
        os  << std::endl << "energy: " << obj.currentEnergy() << std::endl;
        os  << std::endl << "agents: " << std::endl;
        
        for (auto& elem : obj.agents) {
            
            os << elem.second <<  std::endl;
            
        } 
        
        os << obj.stepMap << std::endl;
//        os  << std::endl << "reportTaskMap: " << std::endl << obj.reportTaskMap;
        
        return os;
    }

    virtual void draw(const Render& render) const;
    
    virtual _token::TokenUpdateType updatePath(_agent& agent, _selectInfo&) = 0;
    virtual _token::TokenUpdateType updateRestPath(_agent& agent, _selectInfo&) = 0; 
    virtual _token::TokenUpdateType updateRestChargingPath(_agent& agent, _selectInfo&) = 0;
    virtual _token::TokenUpdateType updateChargingPath(_agent& agent, _selectInfo&) = 0;    
    virtual _token::TokenUpdateType updateTrivialPathToAgent(_agent& agent, _selectInfo&);    
    
    
    void error_site_collision_check() const;
    void error_edge_collision_check() const;
    
    int getOneTaskId(){
        return new_task_ids--;
    }
    
    int giveBackOneTaskId(){
        return new_task_ids++;
    }
    
    void addPendingTask(const _task& task){
        this->pendingTasks.insert(std::pair<unsigned, _task>(task.id(), task));
//        this->reportTaskMap.addTask(task, currentStep);
        if(task.id() >= 0)_serviceTime.insert(std::pair<int, std::pair<bool,unsigned>>(task.id(), std::pair<bool,unsigned>(false, currentStep)));
        this->taskEndpoints.insert(std::pair<unsigned, _site>(task.getDelivery().linearIndex(map.getColumn_size()), task.getDelivery()));  
        this->taskEndpoints.insert(std::pair<unsigned, _site>(task.getPickup().linearIndex(map.getColumn_size()), task.getPickup()));
        
        this->nonTaskDeliveryEndpoints.erase(task.getDelivery().linearIndex(map.getColumn_size()));    
        this->nonTaskDeliveryEndpoints.erase(task.getPickup().linearIndex(map.getColumn_size()));
        
        realTaskCount++;
    }  
    
    void addBackwardTask(unsigned step, const _task& task) {
        
        std::map<unsigned, std::vector<_task>>::iterator it;
        it = this->backwardTasks.find(step);

        if (it != this->backwardTasks.end()) {

            (*it).second.push_back(task);

        } else {
            
            auto it2 = this->backwardTasks.insert(std::pair<unsigned, std::vector<_task>>(step, std::vector<_task>()));
            
            it2.first->second.push_back(task);
            
        }

    }
    
    virtual bool isIdle()const{
        return  backwardTasks.empty() && 
                pendingTasks.empty() &&
                assignedTasks.empty() &&
                runningTasks.empty() &&
                limboTasks.empty();
    }
    
    virtual bool isFinalizedCondition(unsigned lastStepTask)const{
        
        if(currentStep > 655) {
            int i = 0;
        }
        
//        std::cout << currentStep << ": " << this->getPendingTaskAmount() <<  std::endl;
        
        return currentStep >= stepMap.getStep_size() ||
            (   
                currentStep >= lastStepTask && isIdle()
            );
    }
    
//    const ReportTaskMap& getReportTaskMap() const {
//        return reportTaskMap;
//    }
    
    const _agent_energy_system<float>& getAgent_energy_system() const {
        return agent_energy_system;
    }
    
    
//    int idleness() const {
//        return map.getNumBots() - (pendingTasks.size() +  assignedTasks.size() + runningTasks.size());
//    }

    int assignmentTaskAgentId(int taskId) const {
        
        std::map<int, int>::const_iterator it = assignTaskAgent.find(taskId);
        
        if(it != assignTaskAgent.end()){
                
            return it->second;
                            
        }
        
        return -1;
        
    }
    
    const _agent* assignmentTaskAgent(int taskId) const {
        
        std::map<int, int>::const_iterator it = assignTaskAgent.find(taskId);
        
        if(it != assignTaskAgent.end()){
            
            std::map<int, _agent>::const_iterator it2 = agents.find(it->second);
            
            if(it2 != agents.end()){
                
                return &it2->second;
                
            }
            
                            
        }
        
        return nullptr;
        
    }
    
    
    const _agent* agentById(int agentId) const {
        
        std::map<int, _agent>::const_iterator it2 = agents.find(agentId);
            
        if(it2 != agents.end()){

            return &it2->second;

        }     
        
        return nullptr;
        
    }
    
    void dead_agent(int);
    
    unsigned nof_dead_agents()const{
        return dead_agents.size();
    }
    
    bool isDead()const{
        return nof_dead_agents() == map.getNumBots();
    }
    
    
    unsigned getRealTaskCount() const {
        return realTaskCount;
    }
        

private:
    
    friend class _system;
    friend class _system_rl_agent;
    
    void addAgent(const _agent& agent){
//        this->agents.insert(std::pair<unsigned, _agent*>(agent.id(), agent.instance()));
        agents.insert(
                std::pair<unsigned, _agent>(
                    agent.id(), 
                    _agent(agent.id(), agent.currentSite(), agent_energy_system)));
    }
        
    
    
    void stepping() {   
                                 
        reinsert_c_tasks(currentStep++);
        
    } 
    
    
    
    
    int assignmentTaskAgent(const _task& task) const {
        
        std::map<int, int>::const_iterator it = assignTaskAgent.find(task.id());
        
        if(it != assignTaskAgent.end()){
                
            return it->second;
                            
        }
        
        return -1;
        
    }
    
    void setAgentSortOrder(bool agentSortOrder) {
        this->agentSortOrder = agentSortOrder;
    }
    
    
    


               
private:
    bool agentSortOrder = true;
    unsigned currentStep = 0, realTaskCount = 0;
    int new_task_ids = -1;    
    const _map& map;
    _stepMap stepMap;        
    _agent_energy_system<float> agent_energy_system;
    
    std::map<unsigned,_site> nonTaskDeliveryEndpoints, taskEndpoints;    
    
    std::map<unsigned, std::vector<_task>> backwardTasks;//step->task
    std::map<int, _agent> agents;
    std::map<int, std::pair<bool, unsigned>> _serviceTime;
    std::set<int> dead_agents;
    std::map<int, _task> pendingTasks, assignedTasks, runningTasks, realFinishedTasks, auxFinishedTasks, limboTasks;
    std::map<int, int> assignTaskAgent; // task.id()->agent.id()
    
//    ReportTaskMap reportTaskMap;
    
    void reinsert_c_tasks(unsigned step) {
        
//        if(pendingTasks.empty()){
        
            std::map<unsigned, std::vector<_task>>::iterator it = backwardTasks.begin();
            std::vector<unsigned> aux;

            for(; it != backwardTasks.end(); it++){

                if(it->first < step){

                    aux.push_back(it->first);

                    for (auto task : it->second) {

                        addPendingTask(task);

                    }

                }

            }

            for (auto s : aux) {

                backwardTasks.erase(s);

            }
        
//        }

    }
    
    typedef 
    class _dist_agent_comp{
      
    public:
        _dist_agent_comp(
                const _site& site,
                bool reverse=false): site(site), reverse(reverse) {}

        bool operator() (const _agent* lhs, const _agent* rhs) const {

            unsigned lhs_dist = manhattanAlgorithm.solve_distance(lhs->currentSite(), site) + lhs->goalSite().GetStep();
            unsigned rhs_dist = manhattanAlgorithm.solve_distance(rhs->currentSite(), site) + rhs->goalSite().GetStep();

            if (reverse) 
                return (lhs_dist>rhs_dist);
            else 
                return (lhs_dist<rhs_dist);
        }
      
    private:
        const _site& site;
        const bool reverse;
        const _manhattanAlgorithm manhattanAlgorithm;
        
    } dac;
    
    typedef std::priority_queue<_agent*,std::vector<_agent*>, dac> dac_pq;
    
};

#endif /* _TOKEN_H */

