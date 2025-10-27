/* 
 * File:   RL_SystemExperimentExec.h
 * Author: ronaldo
 *
 * Created on 8 de agosto de 2023, 14:41
 */

#ifndef RL_SYSTEMEXPERIMENTEXEC_H
#define RL_SYSTEMEXPERIMENTEXEC_H


#include "Experiment.h"
#include "InstanceMAPD.h"
#include "_system_rl_agent.h"
#include "./../RL/_q_table.h"
#include "./../RL/_q_learning.h"

class RL_SystemExperimentExec : public Experiment<std::string>{
public:
    
    RL_SystemExperimentExec(
            const std::string _id, 
            const _q_table& policy,
            const _taskMap& taskMap,
            TokenPass& token,
            const _state_action_functions& state_action_functions,
            const _reward& reward_function,
            const unsigned ql_nof_steps,
//            const float ql_alfa = .3f, 
//            const float ql_epison = .8f, 
//            const float ql_gamma = .2f,
            const unsigned agent_nof_steps = 1) :
                Experiment<std::string>(_id), 
                policy(policy),
                taskMap(taskMap),
                token(token),
                state_action_functions(state_action_functions),
                reward_function(reward_function),   
//                ql_alfa(ql_alfa), 
//                ql_epison(ql_epison), 
//                ql_gamma(ql_gamma), 
                ql_nof_steps(ql_nof_steps),
                agent_nof_steps(agent_nof_steps){}


    virtual ~RL_SystemExperimentExec(){ }
    
    virtual void run(){
                            
        _reward* reward = reward_function.clone();

        _system_rl_agent sys_agent(
            taskMap, 
            state_action_functions, 
            token, 
            *reward,
            agent_nof_steps);


        _q_learning qle(.0f, .0f, .0f, .0f, .0f, ql_nof_steps);

        qle.cexec(sys_agent, policy);

        delete reward;    
                        
    }
    

private:  
    const _q_table& policy;
    const _taskMap& taskMap;
    TokenPass& token;
    const _state_action_functions& state_action_functions;
    const _reward& reward_function;
//    const float ql_alfa; 
//    const float ql_epison; 
//    const float ql_gamma;
    const unsigned ql_nof_steps;   
    const unsigned agent_nof_steps;  
    
    
};

#endif /* RL_SYSTEMEXPERIMENTEXEC_H */

