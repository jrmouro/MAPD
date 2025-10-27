/* 
 * File:   energy_degradation_reward_5.h
 * Author: ronaldo
 *
 * Created on 27 de novembro de 2024, 17:41
 */

#ifndef DEGRADATION_REWARD_H
#define DEGRADATION_REWARD_H

#include "_agent.h"
#include "_token.h"

class degradation_reward : public _reward{
public:
    
    degradation_reward(const float rate_penalty = 0.0f) :
            rate_penalty(rate_penalty){ }
    
    degradation_reward(const degradation_reward& other) :
            rate_penalty(other.rate_penalty){ }
    
    virtual ~degradation_reward(){}
       
    virtual float result(const TokenPass& token) const { 
        
//        float penalty = token.getPendingTaskAmount() * token.nofFreeAgents() * rate_penalty;
        
        float reward = 1.0f / (token.batteryDegradation() / token.getMap().getNumBots() + 1);
                                                               
        return reward;// - penalty;
        
    }
        
    virtual _reward* clone() const {
        return new degradation_reward(*this);
    }
    
private:
    
    const float rate_penalty;
};

#endif /* DEGRADATION_REWARD_H */

