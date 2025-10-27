/* 
 * File:   _updateEndpointToAgentAlgorithm.h
 * Author: ronaldo
 *
 * Created on 6 de setembro de 2023, 18:52
 */

#ifndef _UPDATEENDPOINTTOAGENTALGORITHM_H
#define _UPDATEENDPOINTTOAGENTALGORITHM_H


#include "_updateToAgentAlgorithm.h"
#include "_selectEndpointToAgentAlgorithm.h"
#include "_updateTrivialPathToAgentAlgorithm.h"

class _selectEndpointToAgentAlgorithm;
class _updateEndpointToAgentAlgorithm  : public _updateToAgentAlgorithm{
    
public:
    
    _updateEndpointToAgentAlgorithm( 
            _selectEndpointToAgentAlgorithm& selectEndpointToAgentAlgorithm):
                selectEndpointToAgentAlgorithm(selectEndpointToAgentAlgorithm){}
    
    _updateEndpointToAgentAlgorithm(const _updateEndpointToAgentAlgorithm& orig):
    selectEndpointToAgentAlgorithm(orig.selectEndpointToAgentAlgorithm){}
    
    virtual ~_updateEndpointToAgentAlgorithm(){}
    
    virtual bool solve(
            _token&, 
            _agent&,
            _selectInfo&) const;
    
    void setEndpointIndexerAlgorithm(_endpointIndexerAlgorithm& endpointIndexerAlgorithm);
    
private:
    
    _selectEndpointToAgentAlgorithm& selectEndpointToAgentAlgorithm;
    _updateTrivialPathToAgentAlgorithm updateTrivialPathToAgentAlgorithm;
    
};

#endif /* _UPDATEENDPOINTTOAGENTALGORITHM_H */

