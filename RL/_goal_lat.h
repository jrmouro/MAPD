
/* 
 * File:   _goal_lat.h
 * Author: ronaldo
 *
 * Created on 16 de janeiro de 2025, 08:49
 */

#ifndef _GOAL_LAT_H
#define _GOAL_LAT_H

#include "_state_question.h"

class _goal_lat : public _state_question{
public:
    
    _goal_lat(){}
    
    _goal_lat(const _goal_lat& orig){}    
    
    virtual ~_goal_lat(){}
    
    virtual std::string id()const {
        return "_goal_lat";
    }
    
    virtual _state_question* clone() const {
        
        return new _goal_lat();
    
    }
    
    virtual unsigned operator()(const agent& a, const env& e) const {
        
        a.getY() - e.
        
    }
    
private:

};

#endif /* _GOAL_LAT_H */

