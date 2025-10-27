/* 
 * File:   _energy_task.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 15:00
 */

#ifndef _ENERGY_TASK_H
#define _ENERGY_TASK_H


#include "_state_question.h"

class _energy_task : public _state_question{
public:
    
    _energy_task(const float rate = 0.5f) : rate(rate) { }

    _energy_task(const _energy_task& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_energy_task:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
        
        unsigned dist_pickup = 0;
        unsigned dist_delivery = 0;
                
        unsigned row = 0, column = 0; 

        if(token.getPendingTaskAmount() > 0) {       
        
            token.listPendingTasks([token, &dist_delivery, &row, &column ](const _task& task){

                row += task.getPickup().GetRow();
                column += task.getPickup().GetColunm();

                dist_delivery += token.getMap().getEndpointsPathAlgorithm()->solve_distance(task.getPickup(), task.getDelivery());

                return false;

            });
            
            _site centroid(row / token.getPendingTaskAmount(), column / token.getPendingTaskAmount());

            dist_delivery *= token.getAgent_energy_system().getEnergy_regime().getCarrying();

            unsigned available_energy = 0;

            token.listConstAgents([&available_energy, &dist_pickup, &token, &centroid](const _agent& agent){

                if(agent.isFree()){

                    available_energy += (agent.getEnergyCurrentLevel() - token.getAgent_energy_system().getCritical_level());

                    dist_pickup += token.getMap().getEndpointsPathAlgorithm()->solve_distance(centroid, agent.currentSite());

                }

                return false;

            });

            float energy_required = dist_delivery * token.getAgent_energy_system().getEnergy_regime().getCarrying() + dist_pickup * token.getAgent_energy_system().getEnergy_regime().getMoving();

            if(available_energy > .0f){

                float aux = (float)energy_required / (float)available_energy * rate;

                if( aux < .5f){             
                    if(aux < .3f){                
                        if(aux < .1f){                    
                            return 0;                    
                        } else if(aux < .2f){                    
                            return 1;                    
                        }                
                        return 2;                
                    } else if(aux < .4f){                
                        return 3;                
                    }                        
                    return 4;            
                } else {            
                    if(aux < .7f){                
                        if(aux < .6f){                    
                            return 5;                    
                        }                 
                        return 6;                
                    } else if(aux < .9f){                
                        if(aux < .8f){                    
                            return 7;                    
                        }  
                        return 8;
                    }              
                }  

            }
        
        } else {
        
            return 0;
        
        }
        
        return 9;    
        
    }
    
    virtual ~_energy_task(){}
    
    virtual _state_question* clone() const {
        return new _energy_task(*this);
    }
    
private:
    
    const float rate;
        
};


#endif /* _ENERGY_TASK_H */

