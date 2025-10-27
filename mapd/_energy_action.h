/* 
 * File:   _energy_action.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 16:13
 */

#ifndef _ENERGY_ACTION_H
#define _ENERGY_ACTION_H

#include "_agent.h"


class _energy_action : public _action_setting{
public:
    
    _energy_action(
        const float charging_c_rate,
        const float energy_charged_rate, 
        const float energy_critical_rate) :
            charging_c_rate(charging_c_rate), 
            energy_charged_rate(energy_charged_rate), 
            energy_critical_rate(energy_critical_rate) { }

    
    _energy_action(const _energy_action& other) :
            charging_c_rate(other.charging_c_rate),
            energy_charged_rate(other.energy_charged_rate),
            energy_critical_rate(other.energy_critical_rate) { }
    
    virtual std::string id()const {
        return "_energy_thresholds:" + std::to_string(charging_c_rate) + std::to_string(energy_critical_rate) + "_" + std::to_string(energy_charged_rate);
    }
    
    
    virtual void operator()(TokenPass& token) const {
        
        token.listAgents([this](_agent& agent){
                                 
            agent.setEnergyChargedLevel(energy_charged_rate * agent.getEnergyMaximumLevel());
            agent.setEnergyCriticalLevel(energy_critical_rate * agent.getEnergyMaximumLevel());
            agent.setEnergyCharging_c_rate(charging_c_rate);
            return false;
            
        });
        
    }
    
    virtual ~_energy_action(){ }
    
    virtual _action_setting* clone() const{
        return new _energy_action(*this);
    }
    
private:
    
    const float 
            charging_c_rate,
            energy_charged_rate,
            energy_critical_rate;
    
};

#endif /* _ENERGY_ACTION_H */

