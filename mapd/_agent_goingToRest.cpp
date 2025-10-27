/* 
 * File:   _agent_gointToRest.cpp
 * Author: ronaldo
 * 
 * Created on 22 de agosto de 2023, 02:55
 */

#include "_agent_goingToRest.h"
#include "_agent_goingToRest_CL.h"
#include "_agent_goingToPickup.h"
#include "_agent_goingToDelivery.h"
#include "_agent_goingToCharging.h"
#include "_agent.h"
#include "_agent_parked.h"
#include "_agent_parked_CL.h"
#include "_agent_dead.h"
#include "_token.h"
#include "Render.h"
#include "Circle.h"
#include "Text.h"
#include "_system.h"

_agent_state* _agent_goingToRest::_instance = nullptr;

int _agent_goingToRest::plannedEnergy(const  _agent& agent) const {
        
    int  unloaded = agent.getAgent_energy_regime().getUnloaded();
    int  moving = agent.getAgent_energy_regime().getMoving();
    int ret = 0;

    agent.currentPath().movingList([unloaded, moving, &ret](const _stepSite& orig, const _stepSite& dest){

        if(orig.match(dest)){

            ret += unloaded;

        } else {

            ret += moving;

        }

        return false;

    });

    return ret;

}

void _agent_goingToRest::onUpdatePath(_token& token, _agent& agent) const {
    
    _selectInfo selectInfo;
        
    _token::TokenUpdateType tut = token.updateRestPath(agent, selectInfo);

    switch(tut){
        
        case _token::TokenUpdateType::none:
            break;

        case _token::TokenUpdateType::task:

            if(agent.isPickupSite()){

                token.runTask(agent.currentTask());

                changeState(agent, _agent_goingToDelivery::getInstance());       

            } else {

                changeState(agent, _agent_goingToPickup::getInstance());

            }

            break;

        case _token::TokenUpdateType::rest:
            break;

        case _token::TokenUpdateType::charging_rest:

            changeState(agent, _agent_goingToCharging::getInstance());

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

void _agent_goingToRest::onAfterStepping(_token& token, _agent& agent) const{
    
    AES aes = agent.energyState();
    
    switch(aes){
        
        case AES::charged:
        case AES::normal:
            
            if(agent.isInGoalSite()){
        
                changeState(agent, _agent_parked::getInstance());       

            }           
            
            break;
        
        case AES::critical:
            
            if(agent.isInGoalSite()){
        
                changeState(agent, _agent_parked_CL::getInstance());       

            } else {
                
                changeState(agent, _agent_goingToRest_CL::getInstance());
                
            }
            
            break;
            
        case AES::dead:
            changeState(agent, _agent_dead::getInstance());
            token.dead_agent(agent.id());
            break;
    }
    
    
}

void _agent_goingToRest::onUpdateEnergy(_token& token, _agent& agent) const {
    
    agent.expendNoCarryngStepping();
        
}

void _agent_goingToRest::onDraw(const Render& render, const _agent& agent) const {

    _agent_state::onDraw(render, agent);    

    sf::Vector2f position(
            agent.currentSite().GetColunm() * render.GetCell().first,
            agent.currentSite().GetRow() * render.GetCell().second);
    
    Text textTaskId(
            "R",
            position + sf::Vector2f(render.GetCell().first / 3, render.GetCell().second / 2),
            sf::Vector2f(render.GetCell().first / 3.3f, render.GetCell().second / 3),
            sf::Color::Blue);

    textTaskId.draw(render);

}
