/* 
 * File:   _carrying_regime_state.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 15:00
 */

#ifndef _CARRYING_REGIME_STATE_H
#define _CARRYING_REGIME_STATE_H


#include "_state_question.h"

class _carrying_regime_state : public _state_question{
public:
    
    _carrying_regime_state(const float rate = 1.0f) : rate(rate) { }

    _carrying_regime_state(const _carrying_regime_state& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_carrying_regime_state:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
                       
        float aux =  token.getAgent_energy_system().getEnergy_regime().getCarrying() * rate;
        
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
    
    virtual ~_carrying_regime_state(){}
    
    virtual _state_question* clone() const {
        return new _carrying_regime_state(*this);
    }
    
private:
    
    const float rate;
        
};


#endif /* _CARRYING_REGIME_STATE_H */

