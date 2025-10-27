/* 
 * File:   agent.h
 * Author: ronaldo
 *
 * Created on 24 de novembro de 2024, 10:38
 */

#ifndef AGENT_H
#define AGENT_H

#include "_rl_agent.h"
#include "env.h"

class agent : public _rl_agent{
public:
    agent(unsigned x, unsigned y, const env& e) : _x(x), _y(y), x(x), y(y), e(e) { }
    
    agent(const agent& other) : _x(other._x), _y(other._y), x(other.x), y(other.y), e(other.e) { }
    
    virtual ~agent(){}
    
    virtual void reset(){
        
        x = _x;
        y = _y;
        
    }
    
    virtual _rl_agent* clone() const {
        return new agent(*this);
    }
            
    virtual unsigned getState() const {
        unsigned s = e.map.size();
        return x * s + y;
    }
    
    virtual unsigned getFinalState() const {
        return e.goal;
    }
    
    virtual unsigned ract(unsigned actionId, float& reward) {
        
        unsigned s = e.map.size();
        
        switch(actionId){
            case 0: // up
                if(y > 0) y -= 1;
                break;
            case 1: // down
                if(y < s - 1) y += 1;
                break;
            case 2: // left
                if(x > 0) x -= 1;
                break;
            case 3: // right
                if(x < s - 1) x += 1;
                break;
        }
        
        unsigned nstate = x * s + y;
        
        if(nstate == e.goal) reward = 1.0f;
                
        return nstate;
        
    }  
    
    virtual unsigned act(unsigned actionId) {
        
        unsigned s = e.map.size();
        
        switch(actionId){
            case 0: // up
                if(y > 0) y -= 1;
                break;
            case 1: // down
                if(y < s - 1) y += 1;
                break;
            case 2: // left
                if(x > 0) x -= 1;
                break;
            case 3: // right
                if(x < s - 1) x += 1;
                break;
        }
                        
        return x * s + y;
        
    }  
    
    friend std::ostream& operator<<(std::ostream& os, const agent& obj) {
        os << "(" << obj.x << ", " << obj.y << ")";
        return os;
    }
    
    unsigned getX() const {
        return x;
    }

    unsigned getY() const {
        return y;
    }

    
private:
    _site curr;
    const _site orig;
};

#endif /* AGENT_H */

