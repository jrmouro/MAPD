/* 
 * File:   _agent_energy_system.h
 * Author: ronaldo
 *
 * Created on 23 de agosto de 2023, 14:34
 */

#ifndef _AGENT_ENERGY_SYSTEM_H
#define _AGENT_ENERGY_SYSTEM_H

#include "_energy_system.h"
#include "_agent_energy_regime.h"
#include "_stepPath.h"
#include "_task.h"
#include "_map.h"



typedef
enum _agent_energy_state : int{
    
    dead,
    critical,
    normal,
    charged,
    none
    
} AES;

template<class CHARGE_UNIT>
class _agent_energy_system : public _energy_system<CHARGE_UNIT>, public Identifiable<std::string>{
    
public:
    
    _agent_energy_system(
        std::string id,
        CHARGE_UNIT current_level, 
        CHARGE_UNIT minimum_level, 
        CHARGE_UNIT maximum_level, 
        CHARGE_UNIT charging, 
        CHARGE_UNIT consumption,
        CHARGE_UNIT charged_level, 
        CHARGE_UNIT critical_level,
        CHARGE_UNIT charging_c_rate,
        CHARGE_UNIT cyclic_degradation_exponent,
        CHARGE_UNIT c_rate_degradation_exponent,
        CHARGE_UNIT scale_degradation_coefficient, 
        CHARGE_UNIT binSize_degradation,
        
        const _agent_energy_regime<float>& energy_regime) :
            _energy_system<CHARGE_UNIT>(
                    current_level, 
                    minimum_level, 
                    maximum_level, 
                    charging, 
                    consumption,
                    charged_level, 
                    critical_level,
                    cyclic_degradation_exponent,
                    c_rate_degradation_exponent,
                    scale_degradation_coefficient, 
                    binSize_degradation),
            _id(id),
            charging_c_rate(charging_c_rate),
            energy_regime(energy_regime){ }
            
    _agent_energy_system(const _agent_energy_system<CHARGE_UNIT>& other) :
        _energy_system<CHARGE_UNIT>(other),
        _id(other._id),
        charging_c_rate(other.charging_c_rate),
        energy_regime(other.energy_regime){ }
    
    virtual ~_agent_energy_system(){}  
    
    virtual std::string id() const {
        return _id + energy_regime.id();
    }
        
    virtual AES energyState() const {        
        if(this->isAtDeadLevel()) return AES::dead;
        if(this->isAtCriticalLevel()) return AES::critical;
        if(this->isAtChargedLevel()) return AES::charged;
        return AES::normal;        
    }    
        
    CHARGE_UNIT getCharging_c_rate() const {
        return charging_c_rate;
    }

    void setCharging_c_rate(CHARGE_UNIT charging_c_rate) {
        this->charging_c_rate = charging_c_rate;
    }
    
    virtual void cumulate(CHARGE_UNIT value) {
        
        _energy_system<CHARGE_UNIT>::cumulate(value * charging_c_rate);
        
    }
    
    const _agent_energy_regime<float>& getEnergy_regime() const {
        return energy_regime;
    }
    
private:
    const std::string _id;
    CHARGE_UNIT charging_c_rate;
    _agent_energy_regime<float> energy_regime;

};

#endif /* _AGENT_ENERGY_SYSTEM_H */

