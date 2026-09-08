/* 
 * File:   TokenPass.h
 * Author: ronaldo
 *
 * Created on 23 de agosto de 2023, 09:06
 */

#ifndef TOKENPASS_H
#define TOKENPASS_H

#include "_token.h"
#include "_updateTokenAlgorithms.h"
#include "_updateTaskToAgentAlgorithm.h"
#include "_updateEndpointToAgentAlgorithm.h"
#include "_closerTaskIndexerThresholdAlgorithm.h"

class TokenPass : public _token{
    
public:
    
    TokenPass(
            const _map& map, 
            const _stepMap& stepMap,
            const _agent_energy_system<float>& agent_energy_system,
            unsigned task_threshold,
            float pickup_threshold = .0f, 
            float delivery_threshold = .0f) : 
                _token(map, stepMap, agent_energy_system), 
                task_threshold(task_threshold),
                pickup_threshold(pickup_threshold),
                delivery_threshold(delivery_threshold){ }
    
    TokenPass(const TokenPass& other) : 
                _token(other), 
                task_threshold(other.task_threshold),
                pickup_threshold(other.pickup_threshold),
                delivery_threshold(other.delivery_threshold){ }

    virtual ~TokenPass(){}
            
    virtual std::string id() const {
        
        return "NP";
        
    }
    
    virtual std::string name() const {
        
        return "NP";
        
    }
    
    virtual TokenPass* getClone() const {
        return new TokenPass(*this);
    }
    
    virtual _token::TokenUpdateType updatePath(_agent& agent, _selectInfo& selectInfo){
                
        auto uta = _updateTokenAlgorithms::getInstance(task_threshold);
                        
        TokenUpdateType ret = TokenUpdateType::none;
    
        if(agent.isInGoalSite()){

            if(uta->getUpdateTaskToAgentAlgorithm().solve(*this, agent, selectInfo)) {

                ret = TokenUpdateType::task;

            } else {
                
                if(selectInfo == _selectInfo::unableCompleteAnyTask){
                
                    if(uta->getUpdateChargingTaskToAgentAlgorithm().solve(*this, agent, selectInfo)) {

                        ret = TokenUpdateType::charging_task;

                    } else {

                        if(uta->getUpdateChargingEndpointToAgentAlgorithm().solve(*this, agent, selectInfo)){

                            ret = TokenUpdateType::charging_rest;

                        } else {

                            try {
                                std::ostringstream stream;
                                stream << "update charging rest path error: " << agent.id() << std::endl;
                                MAPD_EXCEPTION(stream.str());
                            } catch (std::exception& e) {
                                std::cout << e.what() << std::endl;
                                std::abort();
                            }                     

                        }

                    } 
                
                } else {
                    
                    bool flag = isTaskPendingDeliveryEndpoint(agent.currentSite()); // || this->getMap().isPathTypeOfSite(agent.currentSite().GetRow(), agent.currentSite().GetColunm());

                    if(flag){

                        flag = uta->getUpdateRestEndpointToAgentAlgorithm().solve(*this, agent, selectInfo);

                        if(flag){

                            ret = TokenUpdateType::rest;

                        } else {

                            flag = uta->getUpdateChargingEndpointToAgentAlgorithm().solve(*this, agent, selectInfo);

                            if(flag){

                                ret = TokenUpdateType::charging_rest;

                            } else {

                                try {
                                    std::ostringstream stream;
                                    stream << "update charging rest path error: " << agent.id() << std::endl;
                                    MAPD_EXCEPTION(stream.str());
                                } catch (std::exception& e) {
                                    std::cout << e.what() << std::endl;
                                    std::abort();
                                }                     

                            }

                        }

                    } else {

                        flag = uta->getUpdateTrivialPathToAgentAlgorithm().solve(*this, agent, selectInfo);

                        if(flag){

                            ret =  TokenUpdateType::trivial;

                        } else {

                            try {
                                std::ostringstream stream;
                                stream << "update trivial path error:" << std::endl << agent << std::endl<< *this;
                                MAPD_EXCEPTION(stream.str());
                            } catch (std::exception& e) {
                                std::cout << e.what() << std::endl;
                                std::abort();
                            }

                        }

                    }
                                        
                }

            }


        } else {

            try {
                std::ostringstream stream;
                stream << "agent not parked: " << std::endl << agent << std::endl<< *this;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }
    
        return ret;

    }
    
    virtual _token::TokenUpdateType updateRestPath(_agent& agent, _selectInfo& selectInfo){
                
        auto uta = _updateTokenAlgorithms::getInstance(task_threshold);
                        
        TokenUpdateType ret = TokenUpdateType::none;
    
        if(this->anyPendingTask()){
            
            this->deleteAgentMoving(agent);
            agent.setPath(_stepPath(agent.currentSite()));

            if(uta->getUpdateTaskToAgentAlgorithm().solve(*this, agent, selectInfo)) {

                ret = TokenUpdateType::task;

            } else {                                
                    
                bool flag = uta->getUpdateRestEndpointToAgentAlgorithm().solve(*this, agent, selectInfo);

                if(flag){

                    ret = TokenUpdateType::rest;

                } else {

                    flag = uta->getUpdateChargingEndpointToAgentAlgorithm().solve(*this, agent, selectInfo);

                    if(flag){

                        ret = TokenUpdateType::charging_rest;

                    } else {

                        try {
                            std::ostringstream stream;
                            stream << "update charging rest path error: " << agent.id() << std::endl;
                            MAPD_EXCEPTION(stream.str());
                        } catch (std::exception& e) {
                            std::cout << e.what() << std::endl;
                            std::abort();
                        }                     

                    }

                }                   
                
            }

        } 
    
        return ret;

    }
    
    virtual _token::TokenUpdateType updateRestChargingPath(_agent& agent, _selectInfo& selectInfo){
                
        auto uta = _updateTokenAlgorithms::getInstance(task_threshold);
        
        TokenUpdateType ret = TokenUpdateType::none;
    
        if(this->anyPendingTask()){
            
            this->deleteAgentMoving(agent);
            agent.setPath(_stepPath(agent.currentSite()));

            if(uta->getUpdateChargingTaskToAgentAlgorithm().solve(*this, agent, selectInfo)) {

                ret = TokenUpdateType::charging_task;

            } else {
                
                if(uta->getUpdateChargingEndpointToAgentAlgorithm().solve(*this, agent, selectInfo)){

                    ret = TokenUpdateType::charging_rest;

                } else {

                    try {
                        std::ostringstream stream;
                        stream << "update charging rest path error: " << agent.id() << std::endl;
                        MAPD_EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;
                        std::abort();
                    }                     

                }

            }

        }
    
        return ret;

    }
    
    virtual _token::TokenUpdateType updateChargingPath(_agent& agent, _selectInfo& selectInfo){
                
        auto uta = _updateTokenAlgorithms::getInstance(task_threshold);
        
        TokenUpdateType ret = TokenUpdateType::none;
    
        if(agent.isInGoalSite()){

            if(uta->getUpdateChargingTaskToAgentAlgorithm().solve(*this, agent, selectInfo)) {

                ret = TokenUpdateType::charging_task;

            } else {
                
                if(uta->getUpdateChargingEndpointToAgentAlgorithm().solve(*this, agent, selectInfo)){

                    ret = TokenUpdateType::charging_rest;

                } else {

                    if(uta->getUpdateTrivialPathToAgentAlgorithm().solve(*this, agent, selectInfo)){
                        
                        ret =  TokenUpdateType::trivial;                      
                        
                    } else {
                        
                        try {
                            std::ostringstream stream;
                            stream << "update trivial path error:" << std::endl << agent << std::endl<< *this;
                            MAPD_EXCEPTION(stream.str());
                        } catch (std::exception& e) {
                            std::cout << e.what() << std::endl;
                            std::abort();
                        }
                        
                    }

                }

            }

        } else {

            try {
                std::ostringstream stream;
                stream << "agent not parked: " << std::endl << agent << std::endl<< *this;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }
    
        return ret;

    }
    
    
    unsigned getTask_threshold() const {
        return task_threshold;
    }

    void setTask_threshold(unsigned task_threshold) {
        this->task_threshold = task_threshold;
    }
    
    float getDelivery_threshold() const {
        return delivery_threshold;
    }

    void setDelivery_threshold(float delivery_threshold) {
        this->delivery_threshold = delivery_threshold;
    }

    float getPickup_threshold() const {
        return pickup_threshold;
    }

    void setPickup_threshold(float pickup_threshold) {
        this->pickup_threshold = pickup_threshold;
    }

    
protected:
    
    unsigned task_threshold;
    float pickup_threshold = .0f, delivery_threshold = .0f;
    
};

#endif /* TOKENPASS_H */

