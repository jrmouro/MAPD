/* 
 * File:   _energy_critical.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 15:00
 */

#ifndef _ENERGY_CRITICAL_H
#define _ENERGY_CRITICAL_H


#include "_state_question.h"

class _energy_critical : public _state_question{
public:
    
    _energy_critical(const float rate = 1.0f) : rate(rate) { }

    _energy_critical(const _energy_critical& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_energy_critical:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
                        
        unsigned count = 0;
        
        token.listConstAgents([&count](const _agent& agent){
                                    
            //[energia neutralizada] if(agent.isAtEnergyCriticalLevel()) count++;
            
            return false;
            
        });
        
        float aux = (float)count / (float)token.getMap().getNumBots() * rate;
        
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
    
    virtual ~_energy_critical(){}
    
    virtual _state_question* clone() const {
        return new _energy_critical(*this);
    }
    
private:
    
    const float rate;
        
};


#endif /* _ENERGY_CRITICAL_H */

