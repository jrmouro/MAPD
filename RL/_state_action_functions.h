/* 
 * File:   _state_action_functions.h
 * Author: ronaldo
 *
 * Created on 27 de novembro de 2024, 10:15
 */

#ifndef _STATE_ACTION_FUNCTIONS_H
#define _STATE_ACTION_FUNCTIONS_H

#include <vector>
#include <cmath>
#include <functional>

#include "_exception.h"
#include "agent.h"
#include "env.h"
#include "_action_setting.h"
#include "_state_question.h"

class _state_action_functions {
    
public:
    
    _state_action_functions(
        const unsigned degree) :
            degree(degree) { }
    
        
        
    virtual ~_state_action_functions(){
    
        for (auto elem : questions) {
            delete elem;
        }
        
        for (auto elem : actions) {
            delete elem;
        }
    
    }
    
    unsigned state(const agent& a, const env& e) const {
        
        unsigned ret = 0;
        
        unsigned size = questions.size();
        
        for (int i = 0; i < size; i++) {
            
            unsigned response = (*questions[i])(a, e);
            
            unsigned div = 10 / degree;
            
            response = std::min<unsigned>(degree - 1, response / div);
                        
            ret += std::pow(degree, size - 1 - i) * response;

        }
        
        return ret;

    }
    
    void set(unsigned actionId, agent& a, const env& e) const {
        
        if(actionId >= actions.size()){
                
            try {
                std::ostringstream stream;
                stream << "invalid action id";
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }
        
        (*actions[actionId])(a, e);
        
    }
    
    unsigned nof_states()const{
        
        return std::pow(degree, questions.size());
        
    }
    
    unsigned nof_actions()const{
        
        return actions.size();
        
    }
    
    unsigned nof_state_questions()const{
        
        return questions.size();
        
    }
    
    void addStateQuestion(const _state_question& state_question){
        questions.push_back(state_question.clone());
    }
    
    void addActionSetting(const _action_setting& action_setting){
        actions.push_back(action_setting.clone());
    }
    
    void listStates(const std::function<void(unsigned, const std::string&)>& func) const {
        
         listStatesAux(0, 0, "", func);       
        
    }
    
    std::string getActionStr(unsigned actionId) const {
        
        if(actionId >= actions.size()){
                
            try {
                std::ostringstream stream;
                stream << "invalid action id";
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }
        
        return actions[actionId]->id();
        
    }
    
    
    void listQuentions(const std::function<bool(const _state_question&)>& func){
        
        for (auto elem : questions) {
            
            if(func(*elem)) break;

        }
        
    }
    
    void listActions(const std::function<bool(const _action_setting&)>& func){
        
        for (const auto elem : actions) {
            
            if(func(*elem)) break;

        }
        
    }
    
private:
    const unsigned degree;
    std::vector<_state_question*> questions;
    std::vector<_action_setting*> actions;
    
    void listStatesAux(unsigned h, unsigned state, std::string str, const std::function<void(unsigned, const std::string&)>& func) const {
        
        unsigned size = questions.size();
        
        if(h < size){
            
            for (int j = 0; j < degree; j++) {
                                
                listStatesAux(h + 1, state + std::pow(degree, size - 1 - h) * j, str + std::to_string(j), func);

            }
            
        } else {
            
            func(state, str);
                    
        }
        
    }
};

#endif /* _STATE_ACTION_FUNCTIONS_H */

