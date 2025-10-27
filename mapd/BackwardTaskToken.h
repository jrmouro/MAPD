/* 
 * File:   BackwardTaskToken.h
 * Author: ronaldo
 *
 * Created on 23 de agosto de 2023, 09:06
 */

#ifndef BACKWARDTASKTOKEN_H
#define BACKWARDTASKTOKEN_H

#include "TokenPass.h"

class BackwardTaskToken : public ThresholdTokenPass{
    
public:
    
    BackwardTaskToken(
            const _map& map, 
            const _stepMap& stepMap, 
            const _agent_energy_system<float>& agent_energy_system,
            float pickup_threshold,
            float delivery_threshold,
            unsigned task_threshold) :
                ThresholdTokenPass(map, stepMap, agent_energy_system, pickup_threshold, delivery_threshold, task_threshold) { }
    
    BackwardTaskToken(const BackwardTaskToken& other) : 
                ThresholdTokenPass(other){ }

    virtual ~BackwardTaskToken(){}
    
    virtual BackwardTaskToken* getClone() const {
        return new BackwardTaskToken(*this);
    }
    
    virtual std::string name() const {
        
        std::stringstream s;
        s << "BTT(" << pickup_threshold << ":" << delivery_threshold << ")";//["<< _token::name() << "]"; 
        
        return s.str();
        
    }
    
    virtual std::string id() const {
        
        return "BTT";
        
    }
        
    virtual _token::TokenUpdateType updatePath(_agent& agent, _selectInfo& selectInfo){
        
        auto uta = _updateTokenAlgorithms::getInstance(task_threshold, pickup_threshold, delivery_threshold);
                        
        TokenUpdateType ret = TokenUpdateType::none;
    
        if(agent.isInGoalSite()){

            if(uta->getUpdateBackwardTaskToAgentAlgorithm().solve(*this, agent, selectInfo)) {

                ret = TokenUpdateType::task;

            } else {

                bool flag = isTaskPendingDeliveryEndpoint(agent.currentSite()) || 
                    isTaskFuturePendingDeliveryEndpoint(agent.currentSite());
//                    || this->getMap().isPathTypeOfSite(agent.currentSite().GetRow(), agent.currentSite().GetColunm());
                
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
                                stream << "update charging rest path error:" << std::endl << agent;// << std::endl << *this;
                                MAPD_EXCEPTION(stream.str());
                            } catch (std::exception& e) {
                                std::cout << e.what() << std::endl;
                                std::abort();
                            }                     
                            
                        }
                        
                    }
                    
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
    
    virtual _token::TokenUpdateType updateRestPath(_agent& agent, _selectInfo& selectInfo){
        
        auto uta = _updateTokenAlgorithms::getInstance(task_threshold, pickup_threshold, delivery_threshold);
                        
        TokenUpdateType ret = TokenUpdateType::none;
    
        if(this->anyPendingTask()){
            
            this->deleteAgentMoving(agent);
            agent.setPath(_stepPath(agent.currentSite()));

            if(uta->getUpdateBackwardTaskToAgentAlgorithm().solve(*this, agent, selectInfo)) {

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
                            stream << "update charging rest path error:" << std::endl << agent;// << std::endl << *this;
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
        
        auto uta = _updateTokenAlgorithms::getInstance(task_threshold, pickup_threshold, delivery_threshold);
        
        TokenUpdateType ret = TokenUpdateType::none;
    
        if(this->anyPendingTask()){
            
            this->deleteAgentMoving(agent);
            agent.setPath(_stepPath(agent.currentSite()));

            if(uta->getUpdateBackwardChargingTaskToAgentAlgorithm().solve(*this, agent, selectInfo)) {

                ret = TokenUpdateType::charging_task;

            } else {

                if(uta->getUpdateChargingEndpointToAgentAlgorithm().solve(*this, agent, selectInfo)){

                    ret = TokenUpdateType::charging_rest;

                } else {

                    try {
                        std::ostringstream stream;
                        stream << "update charging rest path error:" << std::endl << agent;// << std::endl << *this;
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
        
        auto uta = _updateTokenAlgorithms::getInstance(task_threshold, pickup_threshold, delivery_threshold);
        
        TokenUpdateType ret = TokenUpdateType::none;
    
        if(agent.isInGoalSite()){

            if(uta->getUpdateBackwardChargingTaskToAgentAlgorithm().solve(*this, agent, selectInfo)) {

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

};

#endif /* BACKWARDTASKTOKEN_H */

