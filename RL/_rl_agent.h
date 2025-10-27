/* 
 * File:   _rl_agent.h
 * Author: ronaldo
 *
 * Created on 21 de novembro de 2024, 09:59
 */

#ifndef _RL_AGENT_H
#define _RL_AGENT_H

#include <limits>
#include "_cloneable.h"

class _rl_agent : public _cloneable{
public:
    
    virtual unsigned ract(unsigned /*action id*/, float& /*reward*/) = 0; // return state id  
    virtual unsigned act(unsigned /*action id*/) = 0; // return state id  
    virtual unsigned getState() const = 0;
    virtual unsigned getFinalState() const { return std::numeric_limits<unsigned>::max(); }
    virtual _rl_agent* clone() const = 0;
    
    virtual void reset() = 0;
    
    virtual ~_rl_agent(){ }
    
    
};

#endif /* _RL_AGENT_H */

