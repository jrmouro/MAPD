#include "_selectChargingEndpointToAgentAlgorithm.h"
#include "_taskPathToAgentAlgorithm.h"

bool _selectChargingEndpointToAgentAlgorithm::solve(
        const _token& token,
        const _agent& agent,
        _site& selectedNewSite,
        _stepPath& selectedPath,
        _selectInfo &selectInfo) const {
    
    selectInfo = _selectInfo::noEndpoint;

    std::vector<_site> vsite;

    token.listChargingEndpoints([&vsite, &token, agent, this, &selectInfo](const _site & endpoint) {

        this->endpointIndexerAlgorithm.solve(token, endpoint, agent, vsite);
        
        selectInfo = _selectInfo::allEndPointObstructed;

        return false;

    });

    for (const auto& endpoint : vsite) {

        bool flag = true;

        if (flag) {

            token.listConstAgents([endpoint, agent, &flag](const _agent & otherAgent) {

                if (agent.id() != otherAgent.id() && otherAgent.goalSite().match(endpoint)) { //other agents

                    flag = false;

                    return true;

                }

                return false;

            });

        }

        if (flag) {
            
            selectInfo = _selectInfo::unableCompleteAnyPath;

            selectedNewSite = endpoint;
            
            _stepPath chargingPath(selectedPath);

            flag = pathToAgentAlgorithm.solve(token, agent, selectedNewSite, chargingPath);

            if (flag) {

                flag = agent.isAbleToFulfillChargingNoCarryngPath(token.getMap(), chargingPath);

                if (flag) {
                    
                    chargingPath.pop();
                    selectedPath.progress(chargingPath);
                    selectInfo = _selectInfo::selectedOnePath;

                    return true;

                }

            } 

        }

    }

    return false;

}

