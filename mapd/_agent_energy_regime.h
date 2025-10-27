/* 
 * File:   _agent_energy_regime.h
 * Author: ronaldo
 *
 * Created on 19 de setembro de 2023, 14:43
 */

#ifndef _AGENT_ENERGY_REGIME_H
#define _AGENT_ENERGY_REGIME_H

#include "_stepPath.h"
#include "_task.h"
#include "_map.h"


template<class CHARGE_UNIT>
class _agent_energy_regime : public Identifiable<std::string>{
    
public:
    
    _agent_energy_regime(
            CHARGE_UNIT charging, 
            CHARGE_UNIT unloaded, 
            CHARGE_UNIT moving, 
            CHARGE_UNIT loaded, 
            CHARGE_UNIT carrying) :
                charging(charging), 
                unloaded(unloaded), 
                moving(moving), 
                loaded(loaded), 
                carrying(carrying) { }

    _agent_energy_regime(const _agent_energy_regime<CHARGE_UNIT>& other) :
            charging(other.charging), 
            unloaded(other.unloaded), 
            moving(other.moving), 
            loaded(other.loaded), 
            carrying(other.carrying) { }

    
    virtual ~_agent_energy_regime(){}
    
    virtual std::string id() const {
        return "(" +
                std::to_string(charging) + "," +
                std::to_string(unloaded) + "," +
                std::to_string(moving) + "," +
                std::to_string(loaded) + "," +
                std::to_string(carrying) + ")";
    }
    
    CHARGE_UNIT getCarrying() const {
        return carrying;
    }

    void setCarrying(CHARGE_UNIT carrying) {
        this->carrying = carrying;
    }

    CHARGE_UNIT getCharging() const {
        return charging;
    }

    void setCharging(CHARGE_UNIT charging) {
        this->charging = charging;
    }

    CHARGE_UNIT getLoaded() const {
        return loaded;
    }

    void setLoaded(CHARGE_UNIT loaded) {
        this->loaded = loaded;
    }

    CHARGE_UNIT getMoving() const {
        return moving;
    }

    void setMoving(CHARGE_UNIT moving) {
        this->moving = moving;
    }

    CHARGE_UNIT getUnloaded() const {
        return unloaded;
    }

    void setUnloaded(CHARGE_UNIT unloaded) {
        this->unloaded = unloaded;
    }
    
    CHARGE_UNIT appraiseTaskPath(const _map& map, const _task& task, const _stepPath& path) const{
        
        CHARGE_UNIT ret = 0;

        bool pickup_flag = true, delivery_flag = true;

        path.movingList([&map, &task, &pickup_flag, &delivery_flag, &ret, this](const _stepSite& orig, const _stepSite& dest){

            if(pickup_flag && orig.match(task.getPickup())){

                pickup_flag = false;

            } 

            if(!pickup_flag && delivery_flag && orig.match(task.getDelivery())){

                delivery_flag = false;

            } 

            if(pickup_flag){

                if(orig.match(dest)){

                    ret += this->unloaded;

                } else {

                    ret += this->moving;

                }

            } else {

                if(delivery_flag){ // carrying

                    if(orig.match(dest)){

                        ret += this->loaded;

                    } else {

                        ret += this->carrying;

                    }

                } else { // moving

                    if(orig.match(dest)){

                        ret += this->unloaded;

                    } else {

                        ret += this->moving;

                    }

                }                  

            }

            return false;

        });

        return ret;
    }
    
    CHARGE_UNIT appraiseNoCarryngPath(const _map& map, const _stepPath& path) const{
        
        CHARGE_UNIT ret = 0;

        path.movingList([&map, &ret, this](const _stepSite& orig, const _stepSite& dest){

            if(orig.match(dest)){

                ret += this->unloaded;

            } else {

                ret += this->moving;

            }

            return false;

        });

        return ret;
    }

    friend std::ostream& operator<<(std::ostream& os, const _agent_energy_regime<CHARGE_UNIT>& obj) {
        os  << "(" 
                << obj.charging << "," 
                << obj.unloaded << "," 
                << obj.moving << "," 
                << obj.loaded << ","
                << obj.carrying 
            << ")";
        return os;
    }

    
private:
    
    CHARGE_UNIT charging,
                unloaded,
                moving,
                loaded,
                carrying;

};

#include "_agent_energy_regime.cpp" 

#endif /* _AGENT_ENERGY_REGIME_H */

