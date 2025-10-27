/* 
 * File:   _task_running.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 14:52
 */

#ifndef _TASK_RUNNING_H
#define _TASK_RUNNING_H

#include "_token.h"


class _task_running  : public _state_question {
public:
    
    _task_running(const float rate = 1.0f) : rate(rate) { }

    _task_running(const _task_running& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_task_running:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
        
        float aux = (float)token.nof_runningTasks() / (float)token.getMap().getNumBots() * rate;
        
        if( aux < .33f) 
            return 0;        
        else if(aux < .66f) 
            return 1;
        
        return 2;
        
    }
    
    virtual ~_task_running(){}
    
    virtual _state_question* clone() const {
        return new _task_running(*this);
    }
    
private:
    
    const float rate;
    
};

#endif /* _TASK_RUNNING_H */

