/* 
 * File:   _agent_goingToDelivery.cpp
 * Author: ronaldo
 * 
 * Created on 14 de agosto de 2023, 17:34
 */

#include "_agent_goingToDelivery.h"
#include "_agent_goingToDelivery_CL.h"
#include "_agent_goingToCharging_CL.h"
#include "_agent.h"
#include "_agent_dead.h"
#include "_agent_parked.h"
#include "_agent_parked_CL.h"
#include "_token.h"
#include "Circle.h"
#include "Text.h"
#include "Render.h"
#include "_system.h"

_agent_state* _agent_goingToDelivery::_instance = nullptr;

int _agent_goingToDelivery::plannedEnergy(const  _agent& agent) const {
        
    int  unloaded = agent.getAgent_energy_regime().getUnloaded();
    int  moving = agent.getAgent_energy_regime().getMoving();
    int  loaded = agent.getAgent_energy_regime().getLoaded();
    int  carrying = agent.getAgent_energy_regime().getCarrying();
    int ret = 0;

    bool delivery_flag = true;
    const _task& task = agent.currentTask(); 

    agent.currentPath().movingList([&task, moving, loaded, unloaded, carrying, &delivery_flag, &ret](const _stepSite& orig, const _stepSite& dest){

        if(delivery_flag && orig.match(task.getDelivery())){

            delivery_flag = false;

        }       

        if(delivery_flag){ // carrying

            if(orig.match(dest)){

                ret += loaded;

            } else {

                ret += carrying;

            }

        } else { // moving

            if(orig.match(dest)){

                ret += unloaded;

            } else {

                ret += moving;

            }

        }                  

        return false;

    });

    return ret;

}

void _agent_goingToDelivery::onAfterStepping(_token& token, _agent& agent) const{
    
    AES aes = agent.energyState();
    
    switch(aes){
        
        case AES::normal:
        case AES::charged:
            
            if(agent.isDeliverySite()){
        
                token.finishTask(agent.currentTask());
                
                agent.finishTask();

                changeState(agent, _agent_parked::getInstance());       

            } else if(agent.isChargingDeliverySite()){

                token.finishTask(agent.currentTask());
                
                agent.finishTask();

                changeState(agent, _agent_goingToCharging::getInstance());

            } 
            
            break;
        
        case AES::critical:
            
            if(agent.isDeliverySite()){
        
                token.finishTask(agent.currentTask());
                
                agent.finishTask();

                changeState(agent, _agent_parked_CL::getInstance());       

            } else if(agent.isChargingDeliverySite()){

                token.finishTask(agent.currentTask());
                
                agent.finishTask();

                changeState(agent, _agent_goingToCharging_CL::getInstance());

            } else {
            
                changeState(agent, _agent_goingToDelivery_CL::getInstance());
            
            }
            
            break;
            
        case AES::dead:
            changeState(agent, _agent_dead::getInstance());
            token.dead_agent(agent.id());
            break;
    }
    
}

void _agent_goingToDelivery::onUpdateEnergy(_token& token, _agent& agent) const {
    
    agent.expendCarryngStepping();   
    
}

void _agent_goingToDelivery::onDraw(const Render& render, const _agent& agent) const {
    
    _agent_state::onDraw(render, agent);
    
    

    sf::Vector2f position(
            agent.currentSite().GetColunm() * render.GetCell().first,
            agent.currentSite().GetRow() * render.GetCell().second);

    Circle backgroundTask(
            position + sf::Vector2f(render.GetCell().first / 4, render.GetCell().second / 2),
            sf::Vector2f(render.GetCell().first / 4, render.GetCell().second / 4),
            sf::Color::Cyan);
    
    if (agent.isAssigned()) {
        
        Text textTaskId(
                std::to_string(agent.currentTask().id()),
                position + sf::Vector2f(render.GetCell().first / 3, render.GetCell().second / 2),
                sf::Vector2f(render.GetCell().first / 3.3f, render.GetCell().second / 3),
                sf::Color::Black);

        backgroundTask.draw(render);
        textTaskId.draw(render);
        
    }

}
