/* 
 * File:   _agent_parked.cpp
 * Author: ronaldo
 * 
 * Created on 22 de agosto de 2023, 02:55
 */

#include "_agent_parked.h"
#include "_agent.h"
#include "_agent_goingToPickup.h"
#include "_agent_goingToDelivery.h"
#include "_agent_goingToPickup_CL.h"
#include "_agent_goingToDelivery_CL.h"
#include "_agent_dead.h"
#include "_agent_goingToRest.h"
#include "_agent_goingToCharging.h"
#include "_agent_parked_CL.h"
#include "_token.h"
#include "Render.h"
#include "Circle.h"
#include "Text.h"
#include "_system.h"

_agent_state* _agent_parked::_instance = nullptr;

int _agent_parked::plannedEnergy(const  _agent& agent) const {
        
    int  unloaded = agent.getAgent_energy_regime().getUnloaded();
    int ret = 0;

    agent.currentPath().movingList([unloaded, &ret](const _stepSite& orig, const _stepSite& dest){

        ret += unloaded;

        return false;

    });

    return ret;

}

void _agent_parked::onUpdatePath(_token& token, _agent& agent) const {
    
    _selectInfo selectInfo;
        
    _token::TokenUpdateType tut = token.updatePath(agent, selectInfo);
    
    switch(tut){
        
        case _token::TokenUpdateType::task:
            
            if(agent.isPickupSite()){
        
                token.runTask(agent.currentTask());

                changeState(agent, _agent_goingToDelivery::getInstance());       

            } else {
            
                changeState(agent, _agent_goingToPickup::getInstance());
            
            }
            
            break;
            
        case _token::TokenUpdateType::rest:
            
            changeState(agent, _agent_goingToRest::getInstance());
            
            break;
            
        case _token::TokenUpdateType::charging_task:
            
            if(agent.isPickupSite()){
        
                token.runTask(agent.currentTask());

                changeState(agent, _agent_goingToDelivery_CL::getInstance());       

            } else {
            
                changeState(agent, _agent_goingToPickup_CL::getInstance());
            
            }
            
            break;
            
        case _token::TokenUpdateType::charging_rest:
            
            changeState(agent, _agent_goingToCharging::getInstance());
            
            break;
            
        case _token::TokenUpdateType::trivial:
            break;
            
        case _token::TokenUpdateType::none:
            
            changeState(agent, _agent_dead::getInstance());
            
            break;
            
        default:
            
            try {
                std::ostringstream stream;
                stream << "invalid token update type: " << agent << std::endl;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
    }
    
}

void _agent_parked::onUpdateEnergy(_token& token,  _agent& agent) const {
    
    agent.expendNoCarryngStepping();
    
}

void _agent_parked::onAfterStepping(_token& token,  _agent& agent) const {
    
    AES aes = agent.energyState();
        
    switch(aes){
        case AES::critical:
            changeState(agent, _agent_parked_CL::getInstance());
            break;
        case AES::dead:
            changeState(agent, _agent_dead::getInstance());
            token.dead_agent(agent.id());
            break;
    }
    
}
