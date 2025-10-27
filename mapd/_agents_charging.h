/* 
 * File:   _energy_charged.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 15:04
 */

#ifndef _AGENTS_CHARGING_H
#define _AGENTS_CHARGING_H

#include "_state_question.h"
#include "_agent.h"

class _agents_charging : public _state_question{
public:
    
    _agents_charging(const float rate = 1.0f) : rate(rate) { }

    _agents_charging(const _agents_charging& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_agents_charging:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
                        
        unsigned count = 0;
        
        token.listConstAgents([&count](const _agent& agent){
                                    
            if(agent.isCharging()) count++;
            
            return true;
            
        });
        
        float aux =  ((float)count) / token.getMap().getNumBots() * rate ;
        
        if( aux < .5f){             
            if(aux < .3f){                
                if(aux < .1f){                    
                    return 0;                    
                } else if(aux < .2f){                    
                    return 1;                    
                }                
                return 2;                
            } else if(aux < .4f){                
                return 3;                
            }                        
            return 4;            
        } else {            
            if(aux < .7f){                
                if(aux < .6f){                    
                    return 5;                    
                }                 
                return 6;                
            } else if(aux < .9f){                
                if(aux < .8f){                    
                    return 7;                    
                }  
                return 8;
            }              
        }   
        
        return 9;   
        
    }
    
    virtual ~_agents_charging(){}
    
    virtual _state_question* clone() const {
        return new _agents_charging(*this);
    }
    
private:
    
    const float rate;
        
};

#endif /* _AGENTS_CHARGING_H */

