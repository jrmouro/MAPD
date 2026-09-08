/* 
 * File:   _agent_dead.cpp
 * Author: ronaldo
 * 
 * Created on 25 de agosto de 2023, 11:28
 */

#include <iostream>
#include "_agent_dead.h"
#include "_agent.h"
#include "_agent_goingToDelivery.h"
#include "_token.h"
#include "Render.h"
#include "Text.h"
#include "Circle.h"
#include "_system.h"
#include "MapdException.h"

_agent_state* _agent_dead::_instance = nullptr;

int _agent_dead::plannedEnergy(const  _agent& agent) const {
        
    return 0;

}

void _agent_dead::onUpdatePath(_token& token,  _agent& agent) const{
    
//    try {
//        std::ostringstream stream;
//        stream << "dead agent: " << std::endl << agent;
//        MAPD_EXCEPTION(stream.str());
//    } catch (std::exception& e) {
//        std::cout << e.what() << std::endl;
//        std::abort();
//    }
    
}

//void _agent_dead::onBeforeStepping(_token& token,  _agent& agent) const {    
//
//    try {
//        std::ostringstream stream;
//        stream << "dead agent: " << std::endl << agent;
//        MAPD_EXCEPTION(stream.str());
//    } catch (std::exception& e) {
//        std::cout << e.what() << std::endl;
//        std::abort();
//    }
//}

void _agent_dead::onUpdateEnergy(_token& token,  _agent& agent) const{
    
//    try {
//        std::ostringstream stream;
//        stream << "dead agent: " << std::endl << agent;
//        MAPD_EXCEPTION(stream.str());
//    } catch (std::exception& e) {
//        std::cout << e.what() << std::endl;
//        std::abort();
//    }
}

void _agent_dead::onStepping(_token& token,  _agent& agent) const {
    
//    try {
//        std::ostringstream stream;
//        stream << "dead agent: " << std::endl << agent;
//        MAPD_EXCEPTION(stream.str());
//    } catch (std::exception& e) {
//        std::cout << e.what() << std::endl;
//        std::abort();
//    }
    
}

void _agent_dead::onAfterStepping(_token& token,  _agent& agent) const {

//    try {
//        std::ostringstream stream;
//        stream << "dead agent: " << std::endl << agent;
//        MAPD_EXCEPTION(stream.str());
//    } catch (std::exception& e) {
//        std::cout << e.what() << std::endl;
//        std::abort();
//    }
    
}

void _agent_dead::onDraw(const Render& render, const _agent& agent) const {
   
    sf::Color energy = sf::Color::Green;
    //[energia neutralizada] cor por nível de energia desativada
    // if (agent.isAtEnergyChargedLevel()) {
    //     energy = sf::Color::Blue;
    // } else if (agent.isAtEnergyCriticalLevel()) {
    //     energy = sf::Color::Yellow;
    // } else if (agent.isAtEnergyDeadLevel()) {
    //     energy = sf::Color::Red;
    // }


    sf::Vector2f position(
            agent.currentSite().GetColunm() * render.GetCell().first,
            agent.currentSite().GetRow() * render.GetCell().second);
    
//    sf::Vector2f position2 = position + sf::Vector2f(render.GetCell().first / 2, render.GetCell().second / 4);


    Circle background(
            position,                                          
            sf::Vector2f(render.GetCell().first / 2, 0),
            sf::Color::Black);

    Circle backgroundId(
            position,
            sf::Vector2f(render.GetCell().first / 4, 0),
            sf::Color::Yellow);

    Text textAgentId(
            std::to_string(agent.id()),
            position + sf::Vector2f(render.GetCell().first / 10, 0),
            sf::Vector2f(render.GetCell().first / 2, 0),
            sf::Color::Yellow);
    
    Text energyAgent(
            "dead",
            position + sf::Vector2f(render.GetCell().first / 2, render.GetCell().second / 4),
            sf::Vector2f(render.GetCell().first / 4, render.GetCell().second / 4),
            sf::Color::Red);
    
    background.draw(render);
    textAgentId.draw(render);
    energyAgent.draw(render);
    
}