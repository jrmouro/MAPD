/* 
 * File:   _q_learning.h
 * Author: ronaldo
 *
 * Created on 19 de novembro de 2024, 15:28
 */

#ifndef _Q_LEARNING_H
#define _Q_LEARNING_H


#include <limits>
#include <functional>
#include "_q_table.h"
#include "_rl_agent.h"


class _q_learning {
public:
    
    _q_learning(
        const float alfa, 
        const float epison, 
        const float epson_dec,
        const float epson_min,
        const float gamma,
        const unsigned nof_step) :
            alfa(alfa), 
            epson(epison), 
            epson_dec(epson_dec),
            epson_min(epson_min),
            gamma(gamma),
            nof_step(nof_step){ }

    _q_learning(const _q_learning& other) :
            alfa(other.alfa), 
            epson(other.epson), 
            epson_dec(other.epson_dec),
            epson_min(other.epson_min),
            gamma(other.gamma), 
            nof_step(other.nof_step) { }

    void train(
        const _rl_agent& agent, 
        _q_table& policy, 
        unsigned nof_episode,
        int seed,
        const std::function<void(int, const _rl_agent&, const _q_table&)>& func = [](int, const _rl_agent&, const _q_table&){})const{
        
        std::default_random_engine generator_seed (seed);
        std::uniform_int_distribution<int> distribution_seed(
            std::numeric_limits<int>::min(), 
            std::numeric_limits<int>::max());
        
        for (unsigned i = 0; i < nof_episode; i++) {
            
            _rl_agent* a = agent.clone(); 
            
            exec(*a, policy, distribution_seed(generator_seed));
            
            func(i + 1, *a, policy);
            
            delete a;

        }

        
    }
    
    void exec(
        _rl_agent& agent, 
        _q_table& policy, 
        int seed, 
        const std::function<void(unsigned, const _rl_agent&, const _q_table&)>& func = [](
                unsigned, const _rl_agent&, const _q_table&){})const{
                    
        std::default_random_engine generator_seed (seed);
        std::uniform_int_distribution<int> distribution_seed(
            std::numeric_limits<int>::min(), 
            std::numeric_limits<int>::max());
                    
        std::default_random_engine generator (seed);
        std::uniform_real_distribution<float> distribution (0.0f,1.0f);
        
        unsigned state_id = agent.getState();
        
        unsigned s = 0;
        
//        float e_dec = epson / nof_step;
        
        float e = epson;
        
        while(state_id != agent.getFinalState() && s < nof_step){
            
            unsigned action_id;
            
            if( distribution(generator) < e ){
                
                action_id = policy.getRandomActionId(state_id, distribution_seed(generator_seed));
                
            } else {
                
                action_id = policy.getMaxActionId(state_id);
            }
            
            func(s + 1, agent, policy);
            
            float reward;
            
            unsigned new_state_id = agent.ract(action_id, reward);
            
            float current_q_value = policy.get(state_id, action_id);
            
            float q_value;
            
            if(new_state_id != agent.getFinalState()){
                
                unsigned new_action = policy.getMaxActionId(new_state_id);
                float new_q_value = policy.get(new_state_id, new_action);
                q_value = current_q_value + alfa * (reward + gamma * new_q_value - current_q_value);
                
            } else {
                
                q_value = current_q_value + alfa * (reward);
                
            }
                        
            policy.set(state_id, action_id, q_value);            
            
            state_id = new_state_id;
            
            s++;
            
            e *= epson_dec;
            
            e = std::max<float>(epson_min, e * epson_dec);
            
        }
        
    }
                
                
    void cexec(
        _rl_agent& agent, 
        const _q_table& policy,  
        const std::function<void(unsigned, const _rl_agent&, const _q_table&)>& func = [](
                unsigned, const _rl_agent&, const _q_table&){})const{
                    
        unsigned state_id = agent.getState();
        
        unsigned s = 0;
        
        while(state_id != agent.getFinalState() && s < nof_step){
            
            func(s + 1, agent, policy);
            
            state_id = agent.act(policy.getMaxActionId(state_id));
            
            s++;
            
        }
        
    }      
    
    virtual ~_q_learning(){}
            
private:
    
    const float alfa, epson, gamma, epson_dec, epson_min;  
    unsigned nof_step;

};

#endif /* _Q_LEARNING_H */

