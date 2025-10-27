/* 
 * File:   _aes.h
 * Author: ronaldo
 *
 * Created on 30 de setembro de 2025, 14:56
 */

#ifndef _AES_H
#define _AES_H

#include "_agent_energy_system.h"

class _aes {
public:
    virtual void stepping(_agent_energy_system& energy_system) const = 0;    
};

#endif /* _AES_H */

