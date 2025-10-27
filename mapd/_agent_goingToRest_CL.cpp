/* 
 * File:   _agent_gointToRest_CL.cpp
 * Author: ronaldo
 * 
 * Created on 22 de agosto de 2023, 02:55
 */

#include "_agent_goingToRest_CL.h"
#include "_agent_goingToRest.h"
#include "_agent_goingToPickup_CL.h"
#include "_agent_goingToDelivery_CL.h"
#include "_agent_goingToCharging_CL.h"
#include "_agent.h"
#include "_agent_dead.h"
#include "_agent_parked.h"
#include "_agent_parked_CL.h"
#include "_token.h"
#include "Render.h"
#include "Circle.h"
#include "Text.h"
#include "_system.h"

_agent_state* _agent_goingToRest_CL::_instance = nullptr;

void _agent_goingToRest_CL::onUpdatePath(_token& token, _agent& agent) const {
    
    _selectInfo selectInfo;
                
    _token::TokenUpdateType tut = token.updateRestChargingPath(agent, selectInfo);

    switch(tut){
        
        case _token::TokenUpdateType::none:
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

            changeState(agent, _agent_goingToCharging_CL::getInstance());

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

void _agent_goingToRest_CL::onAfterStepping(_token& token, _agent& agent) const{
    
    AES aes = agent.energyState();
    
    switch(aes){
        
        case AES::charged:
        case AES::normal:
            
            if(agent.isInGoalSite()){
        
                changeState(agent, _agent_parked::getInstance());       

            }  else {
                
                changeState(agent, _agent_goingToRest::getInstance());
                
            }         
            
            break;
        
        case AES::critical:
            
            if(agent.isInGoalSite()){
        
                changeState(agent, _agent_parked_CL::getInstance());       

            } 
            
            break;
            
        case AES::dead:
            changeState(agent, _agent_dead::getInstance());
            token.dead_agent(agent.id());
            break;
    } 
    
}

void _agent_goingToRest_CL::onUpdateEnergy(_token& token, _agent& agent) const {
    
    agent.expendNoCarryngStepping();   
        
}

