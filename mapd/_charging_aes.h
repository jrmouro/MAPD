/* 
 * File:   _charging_aes.h
 * Author: ronaldo
 *
 * Created on 30 de setembro de 2025, 15:22
 */

#ifndef _CHARGING_AES_H
#define _CHARGING_AES_H

#include "_aes.h"

class _charging_aes : public _aes{
public:
    virtual void stepping(_agent_energy_system& energy_system) const {
        
        energy_system.expend(energy_system.getCarryingRegime())
    
    } 
private:

};

#endif /* _CHARGING_AES_H */

