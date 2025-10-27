/* 
 * File:   energy_reward_5.h
 * Author: ronaldo
 *
 * Created on 27 de novembro de 2024, 17:41
 */

#ifndef ENERGY_REWARD_H
#define ENERGY_REWARD_H

#include "_agent.h"
#include "_token.h"

class energy_reward : public _reward{
public:
    
    energy_reward(const float rate_penalty = 16876.0f) :
            rate_penalty(rate_penalty){ }
    
    energy_reward(const energy_reward& other) :
            rate_penalty(other.rate_penalty){ }
    
    virtual ~energy_reward(){}
    
    virtual float result(const TokenPass& token) const { 
        
//        float penalty = token.getPendingTaskAmount() * token.nofFreeAgents() * rate_penalty;
//        
//        float reward = token.getRealFinishedTaskAmount() / token.energyExpenditure();
        
        float penalty = token.batteryDegradation() / token.getMap().getNumBots() * rate_penalty;
        
        float reward = 1.0f / ((float)token.energyExpenditure() / token.getMap().getNumBots() + 1.0f);
                                                               
        return reward - penalty;
        
    }
        
    virtual _reward* clone() const {
        return new energy_reward(*this);
    }
    
private:
    
    const float rate_penalty;
};

#endif /* ENERGY_REWARD_H */

