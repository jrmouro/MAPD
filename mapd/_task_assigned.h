/* 
 * File:   _task_assigned.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 14:40
 */

#ifndef _TASK_ASSIGNED_H
#define _TASK_ASSIGNED_H

#include "_state_question.h"

class _task_assigned  : public _state_question {
public:
    
    _task_assigned(const float rate = 1.0f) : rate(rate) { }

    _task_assigned(const _task_assigned& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_task_assigned:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
        
        float aux = ((float)token.nof_assignedTasks() * (float)token.nof_runningTasks()) / (float)token.getMap().getNumBots() * rate;
        
        if( aux < .33f) 
            return 0;        
        else if(aux < .66f) 
            return 1;
        
        return 2;
        
    }
    
    virtual ~_task_assigned(){}
    
    virtual _state_question* clone() const {
        return new _task_assigned(*this);
    }
    
private:
    
    const float rate;
    
};

#endif /* _TASK_ASSIGNED_H */

