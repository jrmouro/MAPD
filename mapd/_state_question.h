/* 
 * File:   _state_question.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 13:20
 */

#ifndef _STATE_QUESTION_H
#define _STATE_QUESTION_H

#include <string>
#include "Identifiable.h"
#include "TokenPass.h"

class _state_question{
public:
    
    virtual unsigned operator()(const TokenPass&) const = 0;

    virtual ~_state_question(){}
    
    virtual _state_question* clone() const = 0;
    
    virtual std::string id()const = 0;

};

#endif /* _STATE_QUESTION_H */

