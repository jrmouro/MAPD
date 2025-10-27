/* 
 * File:   _system.h
 * Author: ronaldo
 *
 * Created on 15 de agosto de 2023, 09:03
 */

#ifndef _SYSTEM_H
#define _SYSTEM_H

#include <limits>
#include <cmath>
#include <vector>
#include "MapdException.h"
#include "InstanceMAPD.h"
#include "_token.h"
#include "_agent.h"

class _system{
    
public:    
    
    _system(bool agentSortOrder = true, unsigned max_step = std::numeric_limits<unsigned>::max()) :  agentSortOrder(agentSortOrder), max_step(max_step) { }
    
    _system(const _system& other) : agentSortOrder(other.agentSortOrder), max_step(other.max_step) { }
    
    bool step(const _taskMap& taskMap, _token& token) const { 
        
        token.setAgentSortOrder(agentSortOrder);
        
        unsigned lastStepTask = taskMap.getLastTask() + 1;
        
        if(!token.isFinalizedCondition(lastStepTask) && !token.isDead() && token.getCurrentStep() < max_step){
            
            taskMap.listTasksByStep(token.getCurrentStep(), [&token](const _task& task){
                
                token.addPendingTask(task);
                
                return false;
                
            });
            
//            token.listAgents([this, &token](_agent& agent){
            token.listAgentsSortByPickupSiteCentroid([this, &token](_agent& agent){
                
                agent.receive(token);
                
                return false;
                
            });
                    
            token.listAgents([this, &token](_agent& agent){
                
                agent.move(token);
                
                return false;
                
            });
            
            token.stepping();
            
            return true;
                        
        }
        
        return false;
        
    }
    
    void run(const _taskMap& taskMap, _token& token){
        
        token.setAgentSortOrder(agentSortOrder);
      
        unsigned lastStepTask = taskMap.getLastTask() + 1;
        
        while(!token.isFinalizedCondition(lastStepTask) && !token.isDead() && token.getCurrentStep() < max_step){
            
                taskMap.listTasksByStep(token.getCurrentStep(), [&token](const _task& task){

                    token.addPendingTask(task);

                    return false;

                });
                
//                token.listAgents([this, &token](_agent& agent){
                token.listAgentsSortByPickupSiteCentroid([this, &token](_agent& agent){
                
                    agent.receive(token);

                    return false;

                });

                token.listAgents([this, &token](_agent& agent){

                    agent.move(token);

                    return false;

                });

                token.stepping();
                        
        }
                
    }
    
private:
    
    bool agentSortOrder;
    const unsigned max_step;

};

#endif /* _SYSTEM_H */

