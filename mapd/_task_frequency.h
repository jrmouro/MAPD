/* 
 * File:   _task_demand_general.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 13:59
 */

#ifndef _TASK_FREQUENCY_H
#define _TASK_FREQUENCY_H

#include <cmath>
#include "_token.h"
#include "_state_question.h"

class _task_frequency : public _state_question{
public:
    
    _task_frequency(const float rate = 0.1f) : rate(rate) { }
    
    _task_frequency(const _task_frequency& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_task_frequency:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
        
        unsigned nofAgents = token.getMap().getNumBots();
        
        unsigned allTasks = token.getRealTaskCount();

        float aux = (float)(allTasks) / token.getCurrentStep() * rate;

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
    
    virtual ~_task_frequency(){}
    
    virtual _state_question* clone() const {
        return new _task_frequency(*this);
    }
    
private:
    
    const float rate;

};

#endif /* _TASK_FREQUENCY_H */

