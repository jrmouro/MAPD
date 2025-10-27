/* 
 * File:   _ga_solution.cpp
 * Author: ronaldo
 * 
 * Created on 17 de outubro de 2023, 09:55
 */
#include "_ga_solution.h"
#include "_endpointsPathAlgorithm.h"
#include "_closerTaskIndexerAlgorithm.h"
#include "_manhattanAlgorithm.h"

const int _ga_solution::NULL_TASK_ID = -1;

_ga_solution::_ga_solution(unsigned validity) : _validity(validity) {
}

_ga_solution::_ga_solution(
        const _ga_token& token,
        unsigned validity) :
_ga_pseudo_solution(),
_validity(validity) {

    this->greedySolution(token);

}

_ga_solution::_ga_solution(const _ga_solution& other) :
_ga_pseudo_solution(other),
age(other.age),
_validity(other._validity),
allocation_map(other.allocation_map),
evals(other.evals) {
}

_ga_solution::~_ga_solution() {
}

void _ga_solution::disturb(std::default_random_engine& generator) {
    evals.clear();
    allocation_map.clear();
    _ga_pseudo_solution::disturb(generator);
}

void _ga_solution::disturb(unsigned agents_size, unsigned task_size, std::default_random_engine& generator) {
    evals.clear();
    allocation_map.clear();
    _ga_pseudo_solution::disturb(agents_size, task_size, generator);
}

_ga_solution* _ga_solution::get_disturb(std::default_random_engine& generator) const {

    auto ret = new _ga_solution(*this);
    ret->disturb(generator);
    return ret;

}

_ga_solution* _ga_solution::get_disturb(unsigned agents_size, unsigned task_size, std::default_random_engine& generator) const {

    auto ret = new _ga_solution(*this);
    ret->disturb(agents_size, task_size, generator);
    return ret;

}

std::pair<std::pair<_ga_solution*, _ga_solution*>, std::pair<_ga_solution*, _ga_solution*>> _ga_solution::get_crossover(
        const _ga_solution& other,
        unsigned agentsCrossoverPoint,
        unsigned tasksCrossoverPoint) const {

    _ga_solution* childA = new _ga_solution(_validity);
    _ga_solution* childB = new _ga_solution(_validity);
    _ga_solution* childC = new _ga_solution(_validity);
    _ga_solution* childD = new _ga_solution(_validity);

    crossover(*this, other, *childA, *childB, *childC, *childD, agentsCrossoverPoint, tasksCrossoverPoint);

    return std::pair<std::pair<_ga_solution*, _ga_solution*>, std::pair < _ga_solution*, _ga_solution*>>(std::pair<_ga_solution*, _ga_solution*>(childA, childB), std::pair<_ga_solution*, _ga_solution*>(childC, childD));

}

bool _ga_solution::isDominatedBy(const _ga_token& token, _ga_solution& other) {
    
    bool flag = false;
    
    if(this->isEvaluated()){
        
        if(other.isEvaluated()){
            
            for (auto tev : evals) {

                std::map<_ga_solution::EvalType, unsigned>::const_iterator it = other.evals.find(tev.first);

                if (it->second < tev.second) {

                    return false;

                }


                if (tev.second < it->second) {

                    flag = true;

                }


            }  
            
        } else {
            
            try {
                std::ostringstream stream;
                stream << "solution is not avaluated: " << other;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
    } else {
        
        try {
            std::ostringstream stream;
            stream << "solution is not avaluated: " << *this;
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
        
    }
    
    return flag;

}

_ga_solution* _ga_solution::randon(std::default_random_engine& generator) const {

    auto ret = new _ga_solution(*this);

    ret->disturb(generator);

    return ret;

}

_allocation* _ga_solution::clone() const {
    return new _ga_solution(*this);
}

bool _ga_solution::isValid()const {
    return age < _validity;
}

void _ga_solution::revalidate() {
    age = 0;
}

bool _ga_solution::check(const _ga_token& token)const {

    unsigned numPendingTasks = token.numberOfpendingTasks();
    unsigned numAgents = token.numberOfAgents();

    unsigned count = 0;

    if (numAgents == allocation_map.size()) {

        for (const auto& allocPair : allocation_map) {

            for (auto taskId : allocPair.second) {

                if (token.getPendingTaskById(taskId) == nullptr) return true;

                count++;

            }


        }


    }

    return count == numPendingTasks;

}

void _ga_solution::nextPlanningUpdate(
        const _ga_token& token,
        const std::function<bool(int, int)>& function) {

    if (allocation_map.empty()) {

        alloc(token);

    }

    for (int agentId : agents) {

        std::map<int, std::vector<int>>::iterator agent_alloc_it = allocation_map.find(agentId);

        if (agent_alloc_it != allocation_map.end()) {

            if (agent_alloc_it->second.empty()) {

                function(agentId, NULL_TASK_ID);

            } else {

                auto allocTask = agent_alloc_it->second.front();

                if (function(agentId, allocTask)) {

                    for (std::vector<int>::iterator it = tasks.begin(); it != tasks.end(); it++) {

                        if ((*it) == allocTask) {

                            (*it) = NULL_TASK_ID;

                            break;

                        }

                    }

                    agent_alloc_it->second.erase(agent_alloc_it->second.begin());

                }

            }

        } else {

            try {
                std::ostringstream stream;
                stream << "allocation error - agent id not found: " << agentId;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }

    }

    age++;

}

_ga_solution& _ga_solution::operator=(const _ga_solution& right) {

    if (this == &right)
        return *this;

    (_ga_pseudo_solution&) (*this) = (_ga_pseudo_solution&) right;

    age = right.age;
    _validity = right._validity;
    evals = right.evals;
    allocation_map = right.allocation_map;

    return *this;

}

std::ostream& operator<<(std::ostream& os, const _ga_solution& obj) {

//    os << (_ga_pseudo_solution&) obj;

    if (obj.isEvaluated()) {

        os << "makespan eval: " << obj.evals.find(_ga_solution::EvalType::makespan)->second << std::endl;
        os << "energy eval: " << obj.evals.find(_ga_solution::EvalType::energy)->second << std::endl;

    } else {

        os << "is not evaluated" << std::endl;

    }

    return os;

}

bool _ga_solution::isEvaluated()const {
    return !evals.empty();
}

bool _ga_solution::isAllocated()const {
    return !allocation_map.empty();
}

void _ga_solution::alloc(const _ga_token& token) {

    allocation_map.clear();

    unsigned agentsIndex = 0;
    unsigned tasksIndex = 0;

    for (int agent : agents) {

        allocation_map.insert(std::pair<int, std::vector<int>>(agent,std::vector<int>()));

    }

    while (tasksIndex < tasks.size()) {

        if (agentsIndex >= agents.size()) {
            agentsIndex = 0;
        }

        auto agentIt = allocation_map.find(agents[agentsIndex++]);

        if (agentIt != allocation_map.end()) {

            if (tasks[tasksIndex] != NULL_TASK_ID) {

                agentIt->second.push_back(tasks[tasksIndex]);

            }

        } else {

            try {
                std::ostringstream stream;
                stream << "agent id not found: " << agentsIndex - 1;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }

        tasksIndex++;

    }
    
//    std::cout << "aqui";

}

void _ga_solution::greedySolution(const _ga_token& token) {

    _closerTaskIndexerAlgorithm closerTaskIndexerAlgorithm;

    std::vector<_site> agentsSites(token.numberOfAgents());
    std::map<unsigned, _task> pendingTasks;
    std::vector<const _ga_agent*> agentsTemp(token.numberOfAgents(), nullptr);
    std::vector<unsigned> agentsCarryingDistance(token.numberOfAgents(), 0);

    token.listPendingTasks([ &pendingTasks](unsigned index, const _task& task) {

        pendingTasks.insert(std::pair<unsigned, _task>(task.id(), task));

        return false;

    });

    if (token.numberOfpendingTasks() > 0) {

        unsigned r = token.numberOfpendingTasks() % token.numberOfAgents();

        if (r != 0)
            r = token.numberOfAgents() - r;

        tasks.resize(token.numberOfpendingTasks() + r, NULL_TASK_ID);

//        for (int i = 1; i <= r; i++)
//            tasks[tasks.size() - i] = NULL_TASK_ID;

    }

    token.listConstAgents([this, &agentsSites, &agentsTemp](unsigned index, const _ga_agent & agent) {

        agentsTemp[index] = &agent;

        this->allocation_map.insert(
                std::pair<int, std::vector<int>>(
                agent.id(), std::vector<int>()
                )
                );

        agentsSites[index] = agent.currentSite();

        return false;

    });

    while (!pendingTasks.empty()) {

        for (int i = 0; i < agentsTemp.size() && !pendingTasks.empty(); i++) {

            std::vector<_task> taskIndex;
            
            for (auto const& pendingTask : pendingTasks) {
                
                closerTaskIndexerAlgorithm.ga_solve(token, pendingTask.second, agentsSites[i], taskIndex);

            }

//
//            std::map<unsigned, const _task*>::iterator pendingTasks_it = pendingTasks.begin();
//
//            for (; pendingTasks_it != pendingTasks.end(); pendingTasks_it++) {
//
//                closerTaskIndexerAlgorithm.ga_solve(token, *pendingTasks_it->second, agentsSites[i], taskIndex);
//
//            }

            unsigned taskId = taskIndex.front().id();
            
            std::map<unsigned, _task>::iterator pendingTasks_it = pendingTasks.find(taskId);

            if (pendingTasks_it != pendingTasks.end()) {

                std::map<int, std::vector<int>>::iterator alloc_map_it = this->allocation_map.find(agentsTemp[i]->id());

                if (alloc_map_it != this->allocation_map.end()) {

                    alloc_map_it->second.push_back(pendingTasks_it->second.id());

                    agentsSites[i] = pendingTasks_it->second.getDelivery();

                    const unsigned carryingDistance = token.getMap().getEndpointsPathAlgorithm()->solve_distance(
                            pendingTasks_it->second.getPickup(),
                            pendingTasks_it->second.getDelivery());

                    agentsCarryingDistance[i] += carryingDistance;

                    pendingTasks.erase(taskId);

                } else {

                    try {
                        std::ostringstream stream;
                        stream << "agent not found" << this->agents[i];
                        MAPD_EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;
                        std::abort();
                    }

                }

            } else {

                try {
                    std::ostringstream stream;
                    stream << "task id not found" << taskId;
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                }

            }

        }

    }

    while (!agentsCarryingDistance.empty()) {

        int index = 0;
        unsigned distance = 0;

        for (int i = 0; i < agentsCarryingDistance.size(); i++) {

            if (agentsCarryingDistance[i] > distance) {
                index = i;
                distance = agentsCarryingDistance[i];
            }

        }

        auto ita = agentsTemp.begin() + index;
        auto itd = agentsCarryingDistance.begin() + index;

        agents.push_back((*ita)->id());

        agentsCarryingDistance.erase(itd);
        agentsTemp.erase(ita);

    }

    for (int i = 0; i < agents.size(); i++) {

        auto alloc_map_it = this->allocation_map.find(agents[i]);
        if (alloc_map_it != this->allocation_map.end()) {

            unsigned jsize = alloc_map_it->second.size();

            for (int j = 0; j < jsize; j++) {

                unsigned index = i + (agents.size() * j);

                tasks[index] = alloc_map_it->second[j];

            }

        } else {

            try {
                std::ostringstream stream;
                stream << "agent not found" << this->agents[i];
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }

    }
    
//    std::cout << "aqui";

}