/* 
 * File:   _path_threshold.h
 * Author: ronaldo
 *
 * Created on 6 de dezembro de 2024, 07:10
 */

#ifndef _PATH_THRESHOLD_H
#define _PATH_THRESHOLD_H

#include "_state_question.h"
#include "ThresholdTokenPass.h"


class _path_threshold : public _state_question{
public:
    
    enum type{
        pickup,
        delivery
    };
    
    _path_threshold(const type _type, const float rate = 1.0f) : _type(_type), rate(rate) { }
    
    _path_threshold(const _path_threshold& other) : _type(other._type), rate(other.rate)  { }
    
    virtual std::string id()const {
        if(_type == type::pickup)
            return "_ttp_threshold_pickup:" + std::to_string(rate);
        return "_ttp_threshold_delivery:" + std::to_string(rate);
    }

    virtual unsigned operator()(const TokenPass& token) const {
        
        float aux = .0f;
            
        aux = token.getDelivery_threshold() * rate;

        if(_type == type::pickup){
            aux = token.getPickup_threshold() * rate;
        }
        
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

    virtual ~_path_threshold(){}
    
    virtual _state_question* clone() const {
        return new _path_threshold(*this);
    }
    
private:
    const type _type;
    const float rate;
};

#endif /* _PATH_THRESHOLD_H */

