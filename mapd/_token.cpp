#include "_token.h"
#include "_agent.h"
#include "_thresholdAlgorithm.h"
#include "_updateTokenAlgorithms.h"

void _token::dead_agent(int agentId){
    
    std::map<int, _agent>::iterator it = agents.find(agentId);
            
    if(it != agents.end()){
    
        this->dead_agents.insert(agentId);
    
    } else {
        
        try {
            std::ostringstream stream;
            stream << "invalid agent id " << agentId;
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
        
    }
}

void _token::error_site_collision_check() const {

    unsigned count1 = agents.size();

    for (const auto& pagent1 : agents) {

        unsigned count2 = count1;

        for (const auto& pagent2 : agents) {

            if (count2 > 0) {

                if (pagent1.second.id() != pagent2.second.id() &&
                        pagent1.second.currentSite().match(pagent2.second.currentSite())) {

                    try {
                        std::ostringstream stream;
                        stream << "site collision between agent " << pagent1.second.id();
                        stream << " and agent " << pagent2.second.id() << " step(" << currentStep << ")";
                        MAPD_EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;
                        std::abort();
                    }

                }

                count2--;

            } else {

                break;

            }

        }

        count1--;

    }

}

void _token::error_edge_collision_check() const {

    unsigned count1 = agents.size();

    for (const auto& pagent1 : agents) {

        unsigned count2 = count1;

        for (const auto& pagent2 : agents) {

            if (count2 > 0) {

                if (pagent1.second.id() != pagent2.second.id() &&
                        pagent1.second.previousSite().match(pagent2.second.currentSite()) &&
                        pagent2.second.previousSite().match(pagent1.second.currentSite())) {

                    try {
                        std::ostringstream stream;
                        stream << "edge collision between agent " << pagent1.second.id();
                        stream << " and agent " << pagent2.second.id() << " step(" << currentStep << ")";
                        MAPD_EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;
                        std::abort();
                    }

                }

                count2--;

            } else {

                break;

            }

        }

        count1--;

    }

}

void _token::setMoving(const _agent& agent, const _stepPath& path) {

    stepMap.setMoving(path, agent.id());

}

void _token::setMoving(int agentId, const _stepPath& path) {

    stepMap.setMoving(path, agentId);

}


void _token::setMovingSwap(int agentId, const _stepPath& path) {
    
    std::map<int, _agent>::iterator it = agents.find(agentId);
            
    if(it != agents.end()){
        
        it->second.setPathSwap(path);
        
        stepMap.setMoving(path, agentId);   
        
        _selectInfo selectInfo;
        
        if(path.isTrivial()){
            
            updateTrivialPathToAgent(it->second, selectInfo);            
            
        }
        
    } else {                

        try {
            std::ostringstream stream;
            stream << "agent id not found: " << agentId;
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }

    }
    
}

void _token::deleteAgentMoving(const _agent& agent) {

    stepMap.deleteMoving(agent.currentPath(), agent.id());

}

float _token::currentEnergy() const {
    float ret = 0;
    listConstAgents([&ret](const _agent& agent) {
        ret += agent.currentEnergyLevel();
        return false;
    });
    return ret;
}

float _token::energyExpenditure() const {
    float ret = 0;
    listConstAgents([&ret](const _agent& agent) {
        ret += (agent.energyCharging() - agent.currentEnergyLevel());
        return false;
    });
    return ret;
}

float _token::batteryDegradation() const {
    float ret = 0;
    listConstAgents([&ret](const _agent& agent) {
        ret += agent.energySystemDegradation();
        return false;
    });
    return ret;
}

unsigned _token::energyChargingCount() const {
    unsigned ret = 0;
    listConstAgents([&ret](const _agent& agent) {
        ret += agent.energySystemChargingCount();
        return false;
    });
    return ret;
}

float _token::energyCharging() const {
    float ret = 0;
    listConstAgents([&ret](const _agent& agent) {
        ret += agent.energyCharging();
        return false;
    });
    return ret;
}

float _token::energyResidue() const {
    float ret = 0;
    listConstAgents([&ret](const _agent& agent) {
        ret += agent.energyResidue();
        return false;
    });
    return ret;
}

void _token::listAgents(const std::function<bool(_agent&) > function) {

    for (auto& pagent : agents) {

        if (function(pagent.second)) return;

    }
    
}

unsigned _token::nofCriticalEnergyAgents()const{
    
    unsigned ret = 0;
    
    for (auto& pagent : agents) {

        if (pagent.second.isCriticalEnergy()) ret++;
        
    }
    
    return ret;
    
}

unsigned _token::nofChargingAgents()const{
    
    unsigned ret = 0;
    
    for (auto& pagent : agents) {

        if (pagent.second.isCharging()) ret++;
        
    }
    
    return ret;
    
}

unsigned _token::nofFreeAgents()const{
    
    unsigned ret = 0;
    
    for (auto& pagent : agents) {

        if (pagent.second.isFree()) ret++;
        
    }
    
    return ret;
    
}

void _token::listAgentsSortByPickupSiteCentroid(const std::function<bool(_agent&)> function){
    
    unsigned row = 0, column = 0;
    
    if(pendingTasks.size() > 0){
    
        for (auto const &elem : pendingTasks) {

            row += elem.second.getPickup().GetRow();
            column += elem.second.getPickup().GetColunm();

        }
        
        row /= pendingTasks.size();
        column /= pendingTasks.size();
        
        return listAgentsSortBySite(_site(row, column), function);
    
    }
    
    return listAgents(function); 
    
}

void _token::listAgentsSortBySite(const _site& site, const std::function<bool(_agent&)> function){
    
    dac_pq pq(dac(site, agentSortOrder));
    
    for (auto& pagent : agents)  pq.push(&(pagent.second));
    
    while (!pq.empty()) {
        if(function(*pq.top())) return;
        pq.pop();
    }
    
}

void _token::listConstAgents(const std::function<bool(const _agent&) > function) const {

    for (const auto& pagent : agents) {

        if (function(pagent.second)) return;

    }
        
}

void _token::draw(const Render& render) const {

    for (const auto& pagent : agents) {

        pagent.second.draw(render);

    }

}

_token::TokenUpdateType _token::updateTrivialPathToAgent(_agent& agent, _selectInfo& selectInfo) {

    auto uta = _updateTokenAlgorithms::getInstance();

    TokenUpdateType ret = TokenUpdateType::none;
    
    selectInfo = _selectInfo::noTask;

    bool flag = uta->getUpdateTrivialPathToAgentAlgorithm().solve(*this, agent, selectInfo);

    if (flag) {

        ret = TokenUpdateType::trivial;

    } else {

        try {
            std::ostringstream stream;
            stream << "trivial path error " << std::endl << agent;
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }

    }

    return ret;

}

//_token::TokenUpdateType _token::updateChargingTrivialPathToAgent(_agent& agent) {
//
//    auto uta = _updateTokenAlgorithms::getInstance();
//
//    TokenUpdateType ret = TokenUpdateType::none;
//
//    bool flag = uta->getUpdateTrivialPathToAgentAlgorithm().solve(*this, agent);
//
//    if (flag) {
//
//        ret = TokenUpdateType::charging_trivial;
//
//    } else {
//
//        try {
//            std::ostringstream stream;
//            stream << "charging trivial path error " << std::endl << agent;
//            MAPD_EXCEPTION(stream.str());
//        } catch (std::exception& e) {
//            std::cout << e.what() << std::endl;
//            std::abort();
//        }
//
//    }
//
//    return ret;
//
//}