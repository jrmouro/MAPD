/* 
 * File:   _pickup_dispersal.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 13:28
 */

#ifndef _PICKUP_DISPERSAL_H
#define _PICKUP_DISPERSAL_H

#include <cmath>
#include "_state_question.h"

class _pickup_dispersal : public _state_question{
public:
    
    _pickup_dispersal(const float rate = .5f) : rate(rate) { }

    _pickup_dispersal(const _pickup_dispersal& other) : rate(other.rate) { }
    
    virtual std::string id()const {
        return "_pickup_dispersal:" + std::to_string(rate);
    }
    
    virtual unsigned operator()(const TokenPass& token) const {
        
        
        float dist = std::sqrt(token.getMap().getRow_size() * token.getMap().getColumn_size());
                
        unsigned min_row = token.getMap().getRow_size(), min_col = token.getMap().getColumn_size();
        unsigned max_row = 0, max_col = 0;

        token.listPendingTasks([&min_row, &max_row, &min_col, &max_col](const _task& task){
            
            unsigned row = task.getPickup().GetRow();            
            unsigned col = task.getPickup().GetColunm();
            
            if(row < min_row) min_row = row;
            if(col < min_col) min_col = col;
            
            if(row > max_row) max_row = row;
            if(col > max_col) max_col = col;
            
            return false;
            
        });
                
        float aux = std::sqrt((float)(max_row - min_row) * (float)(max_col - min_col)) * rate / dist;
        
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
    
    virtual ~_pickup_dispersal(){}
    
    virtual _state_question* clone() const {
        return new _pickup_dispersal(*this);
    }
    
private:
    
    const float rate;
        
};

#endif /* _PICKUP_DISPERSAL_H */

