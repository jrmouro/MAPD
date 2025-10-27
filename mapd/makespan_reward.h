/* 
 * File:   makespan_reward_5.h
 * Author: ronaldo
 *
 * Created on 27 de novembro de 2024, 17:41
 */

#ifndef MAKESPAN_REWARD_H
#define MAKESPAN_REWARD_H

#include "_agent.h"
#include "_token.h"

class makespan_reward : public _reward{
public:
    
    makespan_reward(const float rate_penalty = 4700.0f) :
            rate_penalty(rate_penalty){ }
    
    makespan_reward(const makespan_reward& other) :
            rate_penalty(other.rate_penalty){ }
    
    virtual ~makespan_reward(){}
       
    virtual float result(const TokenPass& token) const { 
                       
//        float penalty = token.getPendingTaskAmount() * token.nofFreeAgents() * rate_penalty;
//        
//        float reward = token.getRealFinishedTaskAmount() / token.getCurrentStep();
        
        float penalty = token.batteryDegradation() / token.getMap().getNumBots() * rate_penalty;
        
        float reward = 1.0f / ((float)token.getCurrentStep() + 1.0f);
                                                               
        return reward - penalty;
        
    }
        
    virtual _reward* clone() const {
        return new makespan_reward(*this);
    }
    
private:
    
    const float rate_penalty;
};

#endif /* MAKESPAN_REWARD_H */

