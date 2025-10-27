/* 
 * File:   _system_rl_agent.h
 * Author: ronaldo
 *
 * Created on 25 de novembro de 2024, 15:27
 */

#ifndef _SYSTEM_RL_AGENT_H
#define _SYSTEM_RL_AGENT_H

#include "../RL/_rl_agent.h"
#include "TokenPass.h"
#include "_state_action_functions.h"
#include "_reward.h"

class _system_rl_agent : public _rl_agent{
public:
    
    _system_rl_agent(
             
            const _taskMap& taskMap, 
            const _state_action_functions& state_action_functions,
            TokenPass& token, 
            _reward& reward_function,
            unsigned nof_steps = 1) :
        nof_steps(nof_steps),
        taskMap(taskMap), 
        token(token), 
        reward_function(reward_function), 
        state_action_functions(state_action_functions) { }

    _system_rl_agent(const _system_rl_agent& other) :
        nof_steps(other.nof_steps),
        taskMap(other.taskMap), 
        token(other.token), 
        reward_function(other.reward_function), 
        state_action_functions(other.state_action_functions) { }

    
    virtual ~_system_rl_agent(){ }
    
    virtual void reset(){ }
    
    virtual unsigned ract(unsigned actionId, float& reward){
        
        state_action_functions.set(actionId, token);
        
        bool flag = step();
        
        reward = reward_function.result(token);
        
        if(flag || token.isDead()){
            
            return getFinalState();
            
        } 
                
        return state_action_functions.state(token);
        
    }   
    
    virtual unsigned act(unsigned actionId){
        
        state_action_functions.set(actionId, token);
        
        bool flag = step();
                
        if(flag || token.isDead()){
            
            return getFinalState();
            
        } 
                
        return state_action_functions.state(token);
        
    }  
    
    virtual unsigned getState() const {
        
        return state_action_functions.state(token);
        
    }
        
    virtual _rl_agent* clone() const {
        
        return new _system_rl_agent(*this);
                
    }
    
    const _state_action_functions& getState_action_functions() const {
        return state_action_functions;
    }
    
    const TokenPass& getToken() const {
        return token;
    }

    
private:
    const unsigned nof_steps;
    const _taskMap& taskMap;
    TokenPass& token;
    _reward& reward_function;
    const _state_action_functions& state_action_functions;

    
    bool step() const { 
        
        for (int i = 0; i < nof_steps; i++) {
                   
            unsigned lastStepTask = taskMap.getLastTask() + 1;

            if(!token.isFinalizedCondition(lastStepTask)){

                taskMap.listTasksByStep(token.getCurrentStep(), [this](const _task& task){

                    token.addPendingTask(task);

                    return false;

                });

                token.listAgentsSortByPickupSiteCentroid([this](_agent& agent){

                    agent.receive(token);

                    return false;

                });

                token.listAgents([this](_agent& agent){

                    agent.move(token);

                    return false;

                });

                token.stepping();

                return false;

            }
        
        }
        
        return true;
        
    }
    
    

};

#endif /* _SYSTEM_RL_AGENT_H */

