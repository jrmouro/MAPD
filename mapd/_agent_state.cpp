/* 
 * File:   _agent_state.cpp
 * Author: ronaldo
 * 
 * Created on 14 de agosto de 2023, 10:39
 */

#include "_agent_state.h"
#include "Circle.h"
#include "Text.h"
#include "Render.h"
#include "_agent.h"
#include "_token.h"

bool _agent_state::free() const { return true; }
bool _agent_state::charging() const  { return false; }
bool _agent_state::carrying() const  { return false; }
bool _agent_state::critical() const { return false; }

void _agent_state::onUpdatePath(_token& token, _agent& agent) const {}

//void _agent_state::onBeforeStepping(_token& token, _agent& agent) const {}

void _agent_state::onStepping(_token& token, _agent& agent) const {

    agent.stepping();

//    if (token.getCurrentStep() >= 100 && agent.id() == 0) {;
//        int i = 0;
//        for (; i < 5; i++)
//            token.getStepMap().stepView(token.getCurrentStep() + i);        
//        token.getStepMap().stepView(token.getCurrentStep() + i);
//        token.getStepMap().free_agent_view();
//        token.getStepMap().max_step_view();
//        std::cout << std::endl;
//    }

}

void _agent_state::onAfterStepping(_token& token, _agent& agent) const {}

void _agent_state::onDraw(const Render& render, const _agent& agent) const {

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
    
    auto energy_color = sf::Color::White;
    
    //[energia neutralizada]
    // if(agent.isAtEnergyCriticalLevel()){
    //     energy_color = sf::Color::Red;
    // }
    
    Text energyAgent(
            std::to_string(agent.getEnergyCurrentLevel()),
            position + sf::Vector2f(render.GetCell().first / 2, render.GetCell().second / 4),
            sf::Vector2f(render.GetCell().first / 4, render.GetCell().second / 4),
            energy_color); 
    
    
    background.draw(render);
    textAgentId.draw(render);
    energyAgent.draw(render);

}

void _agent_state::changeState(_agent& agent, _agent_state* state) const {
    agent.changeState(state);
}

