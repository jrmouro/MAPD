#include "_selectRestEndpointToAgentAlgorithm.h"
#include "_token.h"


bool _selectRestEndpointToAgentAlgorithm::solve(
        const _token& token,
        const _agent& agent,
        _site& selectedNewSite,
        _stepPath& selectedPath,
        _selectInfo& selectInfo) const {

    std::vector<_site> vsite;
    
    selectInfo = _selectInfo::noEndpoint;
    
    token.listFreeDeliveryPendingEndpoints([&vsite, &token, agent, this, &selectInfo](const _site & endpoint) {
//    token.listNonTaskDeliveryEndpoints([&vsite, &token, agent, this](const _site & endpoint) {

        this->endpointIndexerAlgorithm.solve(token, endpoint, agent, vsite);
        
        selectInfo = _selectInfo::allEndPointObstructed;

        return false;

    });

    for (const auto& endpoint : vsite) {

        bool flag = true;

        if (flag) {

            token.listConstAgents([endpoint, agent, &flag](const _agent& otherAgent) {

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

            _stepPath restPath(selectedPath);

            flag = pathToAgentAlgorithm.solve(token, agent, selectedNewSite, restPath);

            if(flag){

                flag = agent.isAbleToFulfillNoCarryngPath(token.getMap(), restPath);

                if (flag) {

                    restPath.pop();
                    selectedPath.progress(restPath);
                    
                    selectInfo = _selectInfo::selectedOnePath;

                    return true;

                }

            }

        }

    }

    return false;

}

