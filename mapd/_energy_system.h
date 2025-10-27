/* 
 * File:   _energy_system.h
 * Author: ronaldo
 *
 * Created on 23 de agosto de 2023, 10:40
 */

#ifndef _ENERGY_SYSTEM_H
#define _ENERGY_SYSTEM_H

#include <cmath>
#include <vector>
#include "_energy_charge.h"

template<class CHARGE_UNIT>
class _energy_system : public _energy_charge<CHARGE_UNIT>{
    
public:
    
    _energy_system(
            CHARGE_UNIT current_level, 
            CHARGE_UNIT minimum_level, 
            CHARGE_UNIT maximum_level,             
            CHARGE_UNIT charging, 
            CHARGE_UNIT consumption,
            CHARGE_UNIT charged_level, 
            CHARGE_UNIT critical_level,
            CHARGE_UNIT cyclic_degradation_exponent,
            CHARGE_UNIT c_rate_degradation_exponent,
            CHARGE_UNIT scale_degradation_coefficient, 
            CHARGE_UNIT binSize_degradation) :
                _energy_charge<CHARGE_UNIT>(
                    current_level, 
                    minimum_level, 
                    maximum_level,
                    charging, 
                    consumption,
                    cyclic_degradation_exponent,
                    c_rate_degradation_exponent,
                    scale_degradation_coefficient, 
                    binSize_degradation), 
            charged_level(charged_level), 
            critical_level(critical_level) {
    }

    _energy_system(const _energy_system<CHARGE_UNIT>& other) :
            _energy_charge<CHARGE_UNIT>(other),
            charged_level(other.charged_level), 
            critical_level(other.critical_level) { }

    bool isAtDeadLevel() const {
        return critical_level <= this->getMinimum_level();
    }
    
    bool isAtCriticalLevel() const{
        return critical_level >= this->getCurrent_level();
    }
    
    bool isAtChargedLevel() const{
        return charged_level <= this->getCurrent_level();
    }       
    
    CHARGE_UNIT getCharged_level() const {
        return charged_level;
    }

    void setCharged_level(CHARGE_UNIT charged_level) {
        this->charged_level = charged_level;
    }

    CHARGE_UNIT getCritical_level() const {
        return critical_level;
    }

    void setCritical_level(CHARGE_UNIT critical_level) {
        this->critical_level = critical_level;
    }

    
private:
    
    CHARGE_UNIT charged_level, critical_level;
       
};

#endif /* _ENERGY_SYSTEM_H */

