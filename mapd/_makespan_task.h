/* 
 * File:   _makespan_task.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 15:00
 */

#ifndef _MAKESPAN_TASK_H
#define _MAKESPAN_TASK_H


#include "_state_question.h"

class _makespan_task : public _state_question{
public:
    
    _makespan_task(const float rate = 1.0f) : rate(rate) { }

    _makespan_task(const _makespan_task& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_makespan_task:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
        
        float dist = 0;
        
        _site start;
        
        token.listPendingTasks([token, &dist, &start ](const _task& task){
            
            dist += (float)token.getMap().getEndpointsPathAlgorithm()->solve_distance(task.getPickup(), task.getDelivery());
            dist += (float)token.getMap().getEndpointsPathAlgorithm()->solve_distance(start, task.getPickup());
            
            start = task.getDelivery();
            
            return false;
            
        });
        
        dist /= (float)(token.getMap().getRow_size() + token.getMap().getColumn_size());
                  
        float aux = (float)dist / ((float)token.nof_pendingTasks() + 1) * rate;
        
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
    
    virtual ~_makespan_task(){}
    
    virtual _state_question* clone() const {
        return new _makespan_task(*this);
    }
    
private:
    
    const float rate;
        
};


#endif /* _MAKESPAN_TASK_H */

