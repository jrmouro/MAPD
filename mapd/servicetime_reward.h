/* 
 * File:   servicetime_reward_5.h
 * Author: ronaldo
 *
 * Created on 27 de novembro de 2024, 17:41
 */

#ifndef SERVICETIME_REWARD_H
#define SERVICETIME_REWARD_H

#include "_agent.h"
#include "_token.h"

class servicetime_reward : public _reward{
public:
    
    servicetime_reward(const float rate_penalty = 817.0f) :
            rate_penalty(rate_penalty){ }
    
    servicetime_reward(const servicetime_reward& other) :
            rate_penalty(other.rate_penalty){ }
    
    virtual ~servicetime_reward(){}
       
    virtual float result(const TokenPass& token) const { 
        
//        float penalty = token.getPendingTaskAmount() * token.nofFreeAgents() * rate_penalty;
//        
//        float reward = token.getRealFinishedTaskAmount() / (token.serviceTime() + 1);
        
        float penalty = token.batteryDegradation() / token.getMap().getNumBots() * rate_penalty;
        
        float reward = 1.0f / (token.serviceTime() + 1.0f);
                                                               
        return reward - penalty;
        
    }
        
    virtual _reward* clone() const {
        return new servicetime_reward(*this);
    }
    
private:
    
    const float rate_penalty;
};

#endif /* SERVICETIME_REWARD_H */

