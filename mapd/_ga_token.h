/* 
 * File:   _ga_token.h
 * Author: ronaldo
 *
 * Created on 9 de outubro de 2023, 08:51
 */

#ifndef _GA_TOKEN_H
#define _GA_TOKEN_H

#include <map>
#include <functional>
#include "_stepPathAlgorithm.h"
#include "Identifiable.h"
#include "Drawable.h"
#include "Writable.h"
#include "_ga_agent.h"

class _task;
class _stepPath;
class _ga_agent;
class __stepPathAlgorithm;

class _ga_token  : public Identifiable<std::string>, public Drawable, public Writable, public Recoverable{

public:
    
    _ga_token(
            const _map& map, 
            const _agent_energy_system<float>& agent_energy_system);
    
    _ga_token(
            const _map& map, 
            const _stepMap& stepMap,
            const _agent_energy_system<float>& agent_energy_system);  
    
    _ga_token(const _ga_token& other);   
    
    virtual ~_ga_token();
    
    virtual _ga_token* getClone()const;
    
    virtual std::string id() const; 
    
    virtual const std::string& getName() const;      
    virtual void setName(const std::string& name);
    
    virtual int energyExpenditure() const;
    
    virtual void draw(const Render&) const;
    
    virtual void addPendingTask(const _task&);
    virtual void listNonTaskEndpoints(const std::function<bool(const _site&)>& function)const;
    
    virtual bool updateAgentTaskPath(int, int);
    
            
    virtual const _task* getPendingTaskById(int)const;
    virtual void listPendingTasks(const std::function<bool(unsigned, const _task&)>& function) const;    
    virtual void listAgents(const std::function<bool(_ga_agent&)>& function);
    virtual void listConstAgents(const std::function<bool(unsigned, const _ga_agent&)>& function) const;
    
    virtual bool isIdle() const;
    virtual bool isLate() const;
    
    virtual const _ga_agent& getAgentById(int agentId) const;
    
    virtual bool isAgentDelivering(int agentId)const;
    virtual bool isAgentPickuping(int agentId)const;
    virtual bool isAgentAtTrivialPath(int agentId)const;
    
    
    virtual void writeHeader(std::ostream& fs) const;    
    virtual void writeRow(std::ostream& fs) const;   
    
    virtual unsigned getCurrentStep() const;    
    virtual void stepping();    
    virtual unsigned numberOfpendingTasks()const;    
    virtual unsigned numberOfAgents()const;    
    virtual const _map& getMap() const;
    
    virtual const unsigned maxStepSize() const;

    virtual const _agent_energy_system<float>& getAgent_energy_system() const;
    
    virtual unsigned getRunningTaskAmount()const;
    
    virtual unsigned getAssignedTaskAmount()const;
    
    virtual unsigned getPendingTaskAmount()const;
    
    virtual unsigned getFinishedTaskAmount()const;
    
    virtual void error_site_collision_check() const;
    virtual void error_edge_collision_check() const;
    
    virtual unsigned GetMaxPlannedStep() const;
    
    virtual void save(){
        
        if(r_name == nullptr){
            
            for (auto & elem : agents) {
                
                elem.second.save();

            }
            
            r_currentStep = currentStep;
            
            stepMap.save();
            
            r_name = new std::string(_name);
            
            r_nonTaskEndpoints = new std::map<unsigned, _site>(nonTaskEndpoints);
            
            r_pendingTasks = new std::map<int, _task>(pendingTasks);
            r_assignedTasks = new std::map<int, _task>(assignedTasks);
            r_runningTasks = new std::map<int, _task>(runningTasks);
            r_finishedTasks = new std::map<int, _task>(finishedTasks);
            
            r_assignTaskAgent = new std::map<int, int>(assignTaskAgent);
            
            
            
        }
        
    }
    
    virtual void unsave(){
        
        if(r_name != nullptr){
            
            for (auto & elem : agents) {
                
                elem.second.unsave();

            }
                        
            stepMap.unsave();
            
            delete r_name;
            r_name = nullptr;
            
            delete r_nonTaskEndpoints;
            r_nonTaskEndpoints = nullptr;
            
            delete r_pendingTasks;
            r_pendingTasks = nullptr;
            
            delete r_assignedTasks;
            r_assignedTasks = nullptr;
            
            delete r_runningTasks;
            r_runningTasks = nullptr;
            
            delete r_finishedTasks;
            r_finishedTasks = nullptr;
            
            delete r_assignTaskAgent;
            r_assignTaskAgent = nullptr;
            
            
            
        }
        
    }
    
    virtual void restore(){
        
        if(r_nonTaskEndpoints != nullptr){
            
            currentStep = r_currentStep;
            
            for (auto & elem : agents) {
                
                elem.second.restore();

            }
                        
            stepMap.restore();
            
            _name = *r_name;
            delete r_name;
            r_name = nullptr;
            
            nonTaskEndpoints = *r_nonTaskEndpoints;
            delete r_nonTaskEndpoints;
            r_nonTaskEndpoints = nullptr;
            
            pendingTasks = *r_pendingTasks;
            delete r_pendingTasks;
            r_pendingTasks = nullptr;
            
            assignedTasks = *r_assignedTasks;
            delete r_assignedTasks;
            r_assignedTasks = nullptr;
            
            runningTasks = *r_runningTasks;
            delete r_runningTasks;
            r_runningTasks = nullptr;
            
            finishedTasks = *r_finishedTasks;
            delete r_finishedTasks;
            r_finishedTasks = nullptr;            
            
            assignTaskAgent = *r_assignTaskAgent;
            delete r_assignTaskAgent;
            r_assignTaskAgent = nullptr;
                        
        }
        
    }
    
    virtual void viewMap(unsigned from, unsigned to)const{
        stepMap.free_agent_view();
        stepMap.max_step_view();
        stepMap.stepView(from, to);
    }
        
protected:
    
    std::string _name = "GAT", *r_name = nullptr;
    
    const _agent_energy_system<float> agent_energy_system;
    const _map& map;
    
    std::map<int, _ga_agent> agents;
    unsigned currentStep = 0, r_currentStep = 0;
    
private:
    
    friend class _ga_token_p;
    
    _stepMap stepMap;
    
    std::map<unsigned, _site> nonTaskEndpoints, *r_nonTaskEndpoints = nullptr;
    
    std::map<int, _task> 
        pendingTasks, *r_pendingTasks = nullptr,
        assignedTasks, *r_assignedTasks = nullptr,
        runningTasks,  *r_runningTasks = nullptr,
        finishedTasks, *r_finishedTasks = nullptr;       
    
    std::map<int, int> assignTaskAgent, *r_assignTaskAgent = nullptr; 
        
    virtual bool updateAgentRestPathCloserEndpoint(_ga_agent&, const _site&);    
    virtual bool updateAgentTaskPath_pendingTask(_ga_agent&, int, bool);    
    virtual bool updateAgentTaskPath_resting(_ga_agent&, int);
    virtual bool updateAgentTaskPath_going_to_resting(_ga_agent&, int);    
    virtual bool updateAgentTaskPath_going_to_rest_pickuping(_ga_agent&, int);
    virtual bool updateAgentTaskPath_going_to_rest_pickuping_to_pickuping(_ga_agent&, int);
    virtual bool updateAgentTaskPath_delivering(_ga_agent&, int);
    virtual bool updateAgentTaskPath_rest_pickuping(_ga_agent&, int);
    virtual bool updateAgentTaskPath_rest_delivering(_ga_agent&);
    virtual bool updateAgentTaskPath_going_to_rest_delivering_to_delivering(_ga_agent&, int);  
    virtual _ga_agent* getEndpointObstructor(const _ga_agent& agent, const _site& endpoint);  
    
private:
    
    friend class _ga_token_p;
    friend class _r_ga_token;
    friend class _r_ga_token_p;
    
    virtual bool updateAgentTaskPath_pickuping(_ga_agent&, int);
    virtual bool updateAgentTaskPath_going_to_pickuping(_ga_agent&, int);
    virtual bool liberateEndpoint(const _ga_agent& agent, const _site& endpoint);
    
};

#endif /* _GA_TOKEN_H */

