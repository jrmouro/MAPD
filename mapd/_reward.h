/* 
 * File:   _reward.h
 * Author: ronaldo
 *
 * Created on 27 de novembro de 2024, 14:56
 */

#ifndef _REWARD_H
#define _REWARD_H

#include "TokenPass.h"

class _reward {
public:
    virtual float result(const TokenPass&) const = 0;
    virtual _reward* clone() const = 0;
    virtual ~_reward(){}
};

#endif /* _REWARD_H */

