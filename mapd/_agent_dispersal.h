/* 
 * File:   _agent_dispersal.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 13:28
 */

#ifndef _AGENT_DISPERSAL_H
#define _AGENT_DISPERSAL_H

#include <cmath>
#include "_state_question.h"

class _agent_dispersal : public _state_question{
public:
    
    _agent_dispersal(const float rate = .5f) : rate(rate) { }

    _agent_dispersal(const _agent_dispersal& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_agent_dispersal:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
        
        unsigned row = 0, col = 0;

        token.listConstAgents([&row, &col](const _agent& agent){
            
            auto currentSite = agent.currentSite();
            
            row += currentSite.GetRow();
            
            col += currentSite.GetColunm();
            
            return false;
            
        });
        
        float row_center = (float)row / (float)token.getMap().getNumBots();
        float col_center = (float)col / (float)token.getMap().getNumBots();
        
        
        float max_dist = std::sqrt(token.getMap().getRow_size() * token.getMap().getColumn_size()) * rate;
        
        
        
        unsigned count = 0;
        
        token.listConstAgents([row_center, col_center, max_dist, &count](const _agent& agent){
            
            auto currentSite = agent.currentSite();
            
            float row_dist = std::pow<float>(currentSite.GetRow() - row_center, 2);
            float col_dist = std::pow<float>(currentSite.GetColunm() - col_center, 2);
            
            float dist = std::sqrt(row_dist + col_dist);
            
            if(dist <= max_dist) count++;
            
            return false;
            
        });
        
        float aux = (float)count / (float)token.getMap().getNumBots();
        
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
        return 9;    
        
    }
    
    virtual ~_agent_dispersal(){}
    
    virtual _state_question* clone() const {
        return new _agent_dispersal(*this);
    }
    
private:
    
    const float rate;
        
};

#endif /* _AGENT_DISPERSAL_H */

