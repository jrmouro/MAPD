/* 
 * File:   _action_setting.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 16:10
 */

#ifndef _ACTION_SETTING_H
#define _ACTION_SETTING_H

#include "agent.h"
#include "env.h"

class _action_setting {
public:
    virtual void operator()(agent&, const env&) const = 0;
    virtual ~_action_setting(){}
    virtual _action_setting* clone() const = 0;
    
    virtual std::string id()const = 0;
    
private:

};

#endif /* _ACTION_SETTING_H */

