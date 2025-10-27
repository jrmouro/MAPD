/* 
 * File:   _r_ga_token.h
 * Author: ronaldo
 *
 * Created on 22 de dezembro de 2023, 06:08
 */

#ifndef _R_GA_TOKEN_H
#define _R_GA_TOKEN_H

#include "_ga_token.h"

#include "../Map/_r_map.h"
#include "_r_stepMap.h"

class _task;
class _stepPath;
class _ga_agent;
class __stepPathAlgorithm;

using Int_to_Int = _r_map<int,int>;
using unsigned_to_Site = _r_map<unsigned,_site>;
using Int_to_Task = _r_map<int,_task>;

class _r_ga_token  : public _ga_token{

public:
    
    _r_ga_token(
            const _map& map, 
            const _r_stepMap& stepMap,
            const _agent_energy_system& agent_energy_system);  
    
    _r_ga_token(const _r_ga_token& other);  
    
    virtual ~_r_ga_token();
    
    virtual _ga_token* getClone()const;
    
    virtual std::string id() const;
                
    virtual void addPendingTask(const _task&);
    virtual void listNonTaskEndpoints(const std::function<bool(const _site&)>& function)const;
                    
    virtual const _task* getPendingTaskById(int)const;
    
    virtual void listPendingTasks(const std::function<bool(unsigned, const _task&)>& function) const;     
    
    virtual bool isIdle() const;
    virtual bool isLate() const;
          
    virtual void writeRow(std::ostream& fs) const;   
    
    virtual const unsigned maxStepSize() const;
          
    unsigned numberOfpendingTasks()const;    
        
    unsigned getRunningTaskAmount()const;
    
    unsigned getAssignedTaskAmount()const;
    
    unsigned getPendingTaskAmount()const;
    
    unsigned getFinishedTaskAmount()const;
            
    virtual void save(){     
        
        if(r_name == nullptr){
            
            r_name = new std::string(_name);
            
            for (auto & elem : agents) {
                
                elem.second.save();

            }
            
            r_stepMap.save();
            nonTaskEndpoints.save();
            pendingTasks.save(); 
            assignedTasks.save();
            runningTasks.save();
            finishedTasks.save();    
            assignTaskAgent.save();
            
            r_currentStep = currentStep;

            
        }
                
    }
    
    virtual void unsave(){
        
        if(r_name != nullptr){
            
            r_name = nullptr;
            
            for (auto  & elem : agents) {
                
                elem.second.unsave();

            }
            
            r_stepMap.unsave();            
            nonTaskEndpoints.unsave();
            pendingTasks.unsave(); 
            assignedTasks.unsave();
            runningTasks.unsave();
            finishedTasks.unsave();    
            assignTaskAgent.unsave();
                        
        }
        
    }
    
    virtual void restore(){
        
        if(r_name != nullptr){
            
            delete r_name;
            r_name = nullptr;
            
            for (auto  & elem : agents) {
                
                elem.second.restore();

            }
            
            r_stepMap.restore();            
            nonTaskEndpoints.restore();
            pendingTasks.restore(); 
            assignedTasks.restore();
            runningTasks.restore();
            finishedTasks.restore();    
            assignTaskAgent.restore();
            
            currentStep = r_currentStep;
            
        }
        
    }
    
    virtual void viewMap(unsigned from, unsigned to)const{
        r_stepMap.free_agent_view();
        r_stepMap.max_step_view();
        r_stepMap.stepView(from, to);
    }
    
protected:
            
    _r_stepMap r_stepMap;
    unsigned_to_Site nonTaskEndpoints;
    Int_to_Task pendingTasks, assignedTasks, runningTasks, finishedTasks;    
    Int_to_Int assignTaskAgent;          
    
    virtual bool updateAgentRestPathCloserEndpoint(_ga_agent&, const _site&);    
    virtual bool updateAgentTaskPath_pendingTask(_ga_agent&, int, bool);    
    virtual bool updateAgentTaskPath_pickuping(_ga_agent&, int);
    virtual bool updateAgentTaskPath_going_to_rest_pickuping_to_pickuping(_ga_agent&, int);
    virtual bool updateAgentTaskPath_delivering(_ga_agent&, int);
    virtual bool updateAgentTaskPath_rest_pickuping(_ga_agent&, int);
    virtual bool updateAgentTaskPath_rest_delivering(_ga_agent&);
    virtual bool updateAgentTaskPath_going_to_rest_delivering_to_delivering(_ga_agent&, int);  
        
};

#endif /* _R_GA_TOKEN_H */

