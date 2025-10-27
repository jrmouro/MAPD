/* 
 * File:   RL_SystemExperimentTrain.h
 * Author: ronaldo
 *
 * Created on 8 de agosto de 2023, 14:41
 */

#ifndef RL_SYSTEMEXPERIMENTTRAIN_H
#define RL_SYSTEMEXPERIMENTTRAIN_H


#include "Experiment.h"
#include "InstanceMAPD.h"
#include "_system_rl_agent.h"
#include "./../RL/_q_table.h"
#include "./../RL/_q_learning.h"

class RL_SystemExperimentTrain : public Experiment<std::string>{
public:
    
    RL_SystemExperimentTrain(
            const std::string _id, 
            _q_table& policy,
//            const std::string policy_file,
            const int seed,
            const _taskMap& taskMap,
            const TokenPass& token,
            const _state_action_functions& state_action_functions,
            const _reward& reward_function,
            const unsigned ql_nof_step,
            const unsigned ql_nof_episode,
            const float ql_alfa = .3f, 
            const float ql_epison = 1.0f,
            const float ql_epison_dec = .001f,
            const float ql_epison_min = .1f,
            const float ql_gamma = .2f,
            const std::function<void(int, const _rl_agent&, const _q_table&)>& train_callback = [](int episode, const _rl_agent& agent, const _q_table&){
        
                std::cout << "train episode: " << episode << std::endl;

                _system_rl_agent* sa = (_system_rl_agent*)&agent;

                std::cout << " - token address: " << &sa->getToken() << std::endl;
                std::cout << " - AssignedTask: " << sa->getToken().getAssignedTaskAmount() << std::endl;
                std::cout << " - RunningTask: " << sa->getToken().getRunningTaskAmount() << std::endl;
                std::cout << " - FinishedTask: " << sa->getToken().getRealFinishedTaskAmount() << std::endl;
                std::cout << " - PendingTask: " << sa->getToken().getPendingTaskAmount() << std::endl;
                std::cout << " - BackwardTask: " << sa->getToken().getBackwardTaskAmount() << std::endl;
                std::cout << " - energyExpenditure: " << sa->getToken().energyExpenditure() << std::endl;
                std::cout << " - energyCharging: " << sa->getToken().energyCharging() << std::endl;
                std::cout << " - makespan: " << sa->getToken().getCurrentStep() << std::endl;



            },
                    const unsigned agent_nof_steps = 1) :
                Experiment<std::string>(_id), 
                policy(policy),
//                policy_file(policy_file),
                seed(seed),
                taskMap(taskMap),
                token(token),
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
                agent_nof_steps(agent_nof_steps){}


    virtual ~RL_SystemExperimentTrain(){ }
    
    virtual void run(){
                    
        _reward* reward = reward_function.clone();
        
        std::default_random_engine generator_seed (seed);
        std::uniform_int_distribution<int> distribution_seed(
            std::numeric_limits<int>::min(), 
            std::numeric_limits<int>::max());

        _q_learning qlt(ql_alfa, ql_epison, ql_epison_dec,ql_epison_min,ql_gamma, ql_nof_step);

        for (unsigned i = 0; i < ql_nof_episode; i++) {
            
            TokenPass* ttp = token.getClone();
            
            _system_rl_agent sys_agent(
            taskMap, 
            state_action_functions, 
            *ttp, 
            *reward,
            agent_nof_steps); 
            
            qlt.exec(sys_agent, policy, distribution_seed(generator_seed));
            
            train_callback(i + 1, sys_agent, policy);
            
            delete ttp;

        }
          
        delete reward;
                        
    }
    

private:    
    const int seed;
    _q_table& policy;
//    const std::string policy_file;
    const _taskMap& taskMap;
    const TokenPass& token;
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
    
};

#endif /* RL_SYSTEMEXPERIMENTTRAIN_H */

