/* 
 * File:   _agent_goingToPickup.cpp
 * Author: ronaldo
 * 
 * Created on 21 de agosto de 2023, 10:06
 */

#include "_agent_goingToPickup.h"
#include "_agent_goingToPickup_CL.h"
#include "_agent.h"
#include "_agent_goingToDelivery.h"
#include "_agent_goingToDelivery_CL.h"
#include "_agent_dead.h"
#include "_token.h"
#include "Render.h"
#include "Circle.h"
#include "Text.h"
#include "_system.h"

_agent_state* _agent_goingToPickup::_instance = nullptr;

int _agent_goingToPickup::plannedEnergy(const  _agent& agent) const {
        
    int  unloaded = agent.getAgent_energy_regime().getUnloaded();
    int  moving = agent.getAgent_energy_regime().getMoving();
    int  loaded = agent.getAgent_energy_regime().getLoaded();
    int  carrying = agent.getAgent_energy_regime().getCarrying();
    int ret = 0;

    bool pickup_flag = true, delivery_flag = true;
    const _task& task = agent.currentTask(); 

    agent.currentPath().movingList([&task, moving, loaded, unloaded, carrying, &pickup_flag, &delivery_flag, &ret](const _stepSite& orig, const _stepSite& dest){

        if(pickup_flag && orig.match(task.getPickup())){

            pickup_flag = false;

        } 

        if(!pickup_flag && delivery_flag && orig.match(task.getDelivery())){

            delivery_flag = false;

        }                       

        if(pickup_flag){

            if(orig.match(dest)){

                ret += unloaded;

            } else {

                ret += moving;

            }

        } else {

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

        }

        return false;

    });

    return ret;

}

void _agent_goingToPickup::onAfterStepping(_token& token, _agent& agent) const{
    
    AES aes = agent.energyState();
    
    switch(aes){
        
        case AES::charged:
        case AES::normal:
            
            if(agent.isPickupSite()){
        
                token.runTask(agent.currentTask());

                changeState(agent, _agent_goingToDelivery::getInstance());       

            }
            
            break;
        
        case AES::critical:
            
            if(agent.isPickupSite()){
        
                token.runTask(agent.currentTask());

                changeState(agent, _agent_goingToDelivery_CL::getInstance());       

            } else {
                
                changeState(agent, _agent_goingToPickup_CL::getInstance());
                
            }
            
            break;
            
        case AES::dead:
            changeState(agent, _agent_dead::getInstance());
            token.dead_agent(agent.id());
            break;
    }
        
}

void _agent_goingToPickup::onUpdateEnergy(_token& token, _agent& agent) const {
    
    agent.expendNoCarryngStepping();
        
}


void _agent_goingToPickup::onDraw(const Render& render, const _agent& agent) const {

    _agent_state::onDraw(render, agent);    

    sf::Vector2f position(
            agent.currentSite().GetColunm() * render.GetCell().first,
            agent.currentSite().GetRow() * render.GetCell().second);

    Text textTaskId(
            std::to_string(agent.currentTask().id()),
            position + sf::Vector2f(render.GetCell().first / 3, render.GetCell().second / 2),
            sf::Vector2f(render.GetCell().first / 3.3f, render.GetCell().second / 3),
            sf::Color::Cyan);

    textTaskId.draw(render);

}