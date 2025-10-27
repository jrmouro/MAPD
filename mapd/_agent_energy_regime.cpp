//#include "_agent_energy_regime.h"
#include "_stepSite.h" 
#include "_stepPath.h"
#include "_task.h"
#include "_map.h"

//template<class CHARGE_UNIT>
//CHARGE_UNIT _agent_energy_regime<CHARGE_UNIT>::appraiseTaskPath(const _map& map, const _task& task, const _stepPath& path) const {
////        
//    CHARGE_UNIT ret = 0;
//
//    bool pickup_flag = true, delivery_flag = true;
//
//    path.movingList([&map, &task, &pickup_flag, &delivery_flag, &ret, this](const _stepSite& orig, const _stepSite& dest){
//
//        if(pickup_flag && orig.match(task.getPickup())){
//
//            pickup_flag = false;
//
//        } 
//
//        if(!pickup_flag && delivery_flag && orig.match(task.getDelivery())){
//
//            delivery_flag = false;
//
//        } 
//
//        if(pickup_flag){
//
//            if(orig.match(dest)){
//
//                ret += this->unloaded;
//
//            } else {
//
//                ret += this->moving;
//
//            }
//
//        } else {
//
//            if(delivery_flag){ // carrying
//
//                if(orig.match(dest)){
//
//                    ret += this->loaded;
//
//                } else {
//
//                    ret += this->carrying;
//
//                }
//
//            } else { // moving
//
//                if(orig.match(dest)){
//
//                    ret += this->unloaded;
//
//                } else {
//
//                    ret += this->moving;
//
//                }
//
//            }                  
//
//        }
//
//        return false;
//
//    });
//
//    return ret;
//
//}

//template<class CHARGE_UNIT>
//CHARGE_UNIT _agent_energy_regime<CHARGE_UNIT>::appraiseNoCarryngPath(const _map& map, const _stepPath& path) const {
//
//    CHARGE_UNIT ret = 0;
//
//    path.movingList([&map, &ret, this](const _stepSite& orig, const _stepSite& dest){
//
//        if(orig.match(dest)){
//
//            ret += this->unloaded;
//
//        } else {
//
//            ret += this->moving;
//
//        }
//
//        return false;
//
//    });
//
//    return ret;
//
//}