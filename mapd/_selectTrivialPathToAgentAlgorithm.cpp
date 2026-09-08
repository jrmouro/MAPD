/* 
 * File:   _selectTrivialPathToAgentAlgorithm.cpp
 * Author: ronaldo
 * 
 * Created on 6 de setembro de 2023, 16:48
 */

#include "_selectTrivialPathToAgentAlgorithm.h"
#include "_trivialPathAlgorithm.h"
#include "_token.h"

bool _selectTrivialPathToAgentAlgorithm::solve(
        const _token& token,
        const _agent& agent,
        _stepPath& trivialPath,
        _selectInfo& selectInfo) const {
    
    selectInfo = _selectInfo::error;

    if (agent.isInGoalSite()) {
        
        selectInfo = _selectInfo::unableCompleteAnyPath;

        _trivialPathAlgorithm trivialPathAlgorithm;

        trivialPathAlgorithm.solve(agent.currentSite(), trivialPath);
        
        bool flag = true; //[energia neutralizada] (era: agent.isAbleToFulfillTrivialPath(token.getMap(), trivialPath))
        
        if(flag){
            
            selectInfo = _selectInfo::selectedOnePath;
            
        } else {
        
            selectInfo = _selectInfo::unableCompleteAnyPath;
        
        }
        
        return flag;
        
    }

    try {
        std::ostringstream stream;
        stream << "agent is not in finished path " << std::endl << agent;
        MAPD_EXCEPTION(stream.str());
    } catch (std::exception& e) {
        std::cout << e.what() << std::endl;
        std::abort();
    }
    
    return false;

}