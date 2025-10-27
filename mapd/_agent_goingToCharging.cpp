/* 
 * File:   _agent_gointToRest.cpp
 * Author: ronaldo
 * 
 * Created on 22 de agosto de 2023, 02:55
 */

#include "_agent_goingToCharging.h"
#include "_agent_goingToCharging_CL.h"
#include "_agent.h"
#include "_agent_charging.h"
#include "_agent_charging_CL.h"
#include "_agent_dead.h"
#include "_token.h"
#include "Render.h"
#include "Circle.h"
#include "Text.h"
#include "_system.h"

_agent_state* _agent_goingToCharging::_instance = nullptr;

int _agent_goingToCharging::plannedEnergy(const  _agent& agent) const {
        
    int  unloaded = agent.getAgent_energy_regime().getUnloaded();
    int  moving = agent.getAgent_energy_regime().getMoving();
    int ret = 0;

    agent.currentPath().movingList([moving, unloaded, &ret](const _stepSite& orig, const _stepSite& dest){

        if(orig.match(dest)){

            ret += unloaded;

        } else {

            ret += moving;

        }

        return false;

    });

    return ret;

}

void _agent_goingToCharging::onAfterStepping(_token& token, _agent& agent) const{
    
    AES aes = agent.energyState();    
        
    switch(aes){
        
        case AES::normal:
            
        case AES::charged:
            
            if(agent.isInGoalSite()){
        
                changeState(agent, _agent_charging::getInstance()); 

            }            
            
            break;        
        
        case AES::critical:
            
            if(agent.isInGoalSite()){
        
                changeState(agent, _agent_charging_CL::getInstance()); 

            } else {
                
                changeState(agent, _agent_goingToCharging_CL::getInstance());
            
            }
            
            break;
            
        case AES::dead:
            changeState(agent, _agent_dead::getInstance());
            token.dead_agent(agent.id());
            break;
    }
    
}

void _agent_goingToCharging::onUpdateEnergy(_token& token, _agent& agent) const {
    
    agent.expendNoCarryngStepping();    
    
}

void _agent_goingToCharging::onDraw(const Render& render, const _agent& agent) const {

    _agent_state::onDraw(render, agent);    

    sf::Vector2f position(
            agent.currentSite().GetColunm() * render.GetCell().first,
            agent.currentSite().GetRow() * render.GetCell().second);

    Text textTaskId(
            "C",
            position + sf::Vector2f(render.GetCell().first / 3, render.GetCell().second / 2),
            sf::Vector2f(render.GetCell().first / 3.3f, render.GetCell().second / 3),
            sf::Color::Yellow);

    textTaskId.draw(render);

}
