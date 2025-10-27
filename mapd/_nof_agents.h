/* 
 * File:   _env_dispersal.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 13:28
 */

#ifndef _NOF_AGENTS_H
#define _NOF_AGENTS_H

#include <cmath>
#include "_state_question.h"

class _nof_agents : public _state_question{
public:
    
    _nof_agents(const float rate) : rate(rate) { } // rate = 1/(B*r*c)

    _nof_agents(const _nof_agents& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_nof_agents:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
        
        float aux =    rate * token.getMap().getNumBots();
         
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
    
    virtual ~_nof_agents(){}
    
    virtual _state_question* clone() const {
        return new _nof_agents(*this);
    }
    
private:
    
    const float rate;
        
};

#endif /* _NOF_AGENTS_H */

