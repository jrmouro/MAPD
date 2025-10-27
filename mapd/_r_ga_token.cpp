
/* 
 * File:   _r_ga_token.cpp
 * Author: ronaldo
 * 
 * Created on 22 de dezembro de 2023, 06:08
 */

#include "_r_ga_token.h"
#include "_ga_agent.h"
#include "_stepPath.h"
#include "_task.h"
#include "_closerEndpointIndexerAlgorithm.h"

_r_ga_token::_r_ga_token(
        const _map& map,
        const _r_stepMap& stepMap,
        const _agent_energy_system& agent_energy_system) :
_ga_token(map, agent_energy_system),
r_stepMap(stepMap) {

    map.listBotsEndPoints([this, agent_energy_system](unsigned botId, const _site & endpoint) {

        agents.insert(
                std::pair<unsigned, _ga_agent>(
                botId,
                _ga_agent(
                botId,
                _stepSite(0, endpoint.GetRow(), endpoint.GetColunm()),
                agent_energy_system)));

        return false;

    });

    map.listEndpoints([this, map](const _site & endpoint) {

//        nonTaskEndpoints.insert(std::pair<unsigned, _site>(
//                endpoint.linearIndex(map.getColumn_size()),
//                endpoint));
        
        nonTaskEndpoints.add(endpoint.linearIndex(map.getColumn_size()), endpoint);

        return false;

    });



}

_r_ga_token::_r_ga_token(const _r_ga_token& other) :
_ga_token(other),
r_stepMap(other.r_stepMap),
nonTaskEndpoints(other.nonTaskEndpoints),
pendingTasks(other.pendingTasks),
assignedTasks(other.assignedTasks),
runningTasks(other.runningTasks),
finishedTasks(other.finishedTasks),
assignTaskAgent(other.assignTaskAgent){
    
    
    if(other.r_name != nullptr){
            
        r_name = new std::string(other._name);
            
    }
    
}

_r_ga_token::~_r_ga_token() {
    
    if(r_name != nullptr){
            
        delete r_name;
            
    }
}

void _r_ga_token::writeRow(std::ostream& fs) const {
    Writable::strWrite(*this, fs, id(), true);
    Writable::strWrite(*this, fs, getName(), true);
    Writable::uintWrite(*this, fs, currentStep, true);
    Writable::strWrite(*this, fs, agent_energy_system.id(), true);
    Writable::intWrite(*this, fs, energyExpenditure(), true);
    Writable::uintWrite(*this, fs, finishedTasks.size(), false);
}

const unsigned _r_ga_token::maxStepSize() const{
    return r_stepMap.getStep_size();
}

unsigned _r_ga_token::numberOfpendingTasks()const {
    return pendingTasks.size();
}

unsigned _r_ga_token::getRunningTaskAmount()const {
    return runningTasks.size();
}

unsigned _r_ga_token::getAssignedTaskAmount()const {
    return assignedTasks.size();
}

unsigned _r_ga_token::getPendingTaskAmount()const {
    return pendingTasks.size();
}

unsigned _r_ga_token::getFinishedTaskAmount()const {
    return finishedTasks.size();
}

_ga_token* _r_ga_token::getClone()const {
        return new _r_ga_token(*this);
}

std::string _r_ga_token::id() const {
    return "RGAT";
}

bool _r_ga_token::isIdle()const {

    return pendingTasks.empty() && runningTasks.empty();

}

bool _r_ga_token::isLate()const {

    return !pendingTasks.empty();

}

bool _r_ga_token::updateAgentRestPathCloserEndpoint(_ga_agent& agent, const _site& closerEndpoint) {

    _stepAstarAlgorithm astar;

    _closerEndpointIndexerAlgorithm closerEndpointIndexerAlgorithm;

    std::vector<_site> vsite;

    listNonTaskEndpoints([&closerEndpointIndexerAlgorithm, &vsite, &agent, &closerEndpoint, this](const _site & endpoint) {

        closerEndpointIndexerAlgorithm.epa_solve(*this->map.getEndpointsPathAlgorithm(), endpoint, closerEndpoint, vsite);

        return false;

    });

    for (auto& endpoint : vsite) {

        bool flag = true;

        listConstAgents([&endpoint, &agent, &flag](unsigned index, const _ga_agent & otherAgent) {

            if (agent.id() != otherAgent.id() && otherAgent.goalSite().match(endpoint)) { //other agents

                flag = false;

                return true;

            }

            return false;

        });

        if (flag) {

            _stepPath newAgentPath(agent.goalSite());
            bool flag = astar.solve(r_stepMap, newAgentPath, endpoint, agent.id());

            if (flag) {

                if (newAgentPath.isTrivial()) {
                    
                    try {
                        std::ostringstream stream;
                        stream << "trivial path to rest endpoint";
                        MAPD_EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;
                        std::abort();
                    }
                    

                }


                r_stepMap.setMoving(newAgentPath, agent.id());
                newAgentPath.pop();
                agent.progressPath(newAgentPath);

                return true;

            } else {

                try {
                    std::ostringstream stream;
                    stream << "no task endpoint site path not found" << endpoint;
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                }

            }

        }

    }

    try {
        std::ostringstream stream;
        stream << "no endpoint available";
        MAPD_EXCEPTION(stream.str());
    } catch (std::exception& e) {
        std::cout << e.what() << std::endl;
        std::abort();
    }

    return false;

}

bool _r_ga_token::updateAgentTaskPath_pendingTask(_ga_agent& agent, int newTaskId, bool trivialPath){
    
    bool ret = false;
    
    _stepPath newAgentPath(agent.currentSite());
    
    agent.unassignTask();
    agent.setStateFree();
    
    _task pendingTask;
    
    if(pendingTasks.has(newTaskId, pendingTask)){
        
    
    
//    std::map<int, _task>::const_iterator new_task_it = pendingTasks.find(newTaskId);

//    if (new_task_it != pendingTasks.end()) {

//        const _task pendingTask = new_task_it->second;
        
        if (pendingTask.getPickup().match(pendingTask.getDelivery())) { // innocuous pending task   

//            finishedTasks.insert(std::pair<int, _task>(pendingTask.id(), pendingTask));
//            pendingTasks.erase(new_task_it);
//            assignTaskAgent.insert(std::pair<int, int>(pendingTask.id(), agent.id()));
            
            finishedTasks.add(pendingTask.id(), pendingTask);
            pendingTasks.del(pendingTask.id());
            assignTaskAgent.add(pendingTask.id(), agent.id());
            
            ret = true;
            
            if(!trivialPath){
                
                return true;
                
            }

        } else { // go to pickup   
            
            
            
            agent.assignTask(pendingTask);

            if (agent.currentSite().match(pendingTask.getPickup())) {

//                runningTasks.insert(std::pair<int, _task>(pendingTask.id(), pendingTask));
//                pendingTasks.erase(new_task_it);
//                assignTaskAgent.insert(std::pair<int, int>(pendingTask.id(), agent.id()));
                
                runningTasks.add(pendingTask.id(), pendingTask);
                pendingTasks.del(pendingTask.id());
                assignTaskAgent.add(pendingTask.id(), agent.id());
                
                agent.setStateBuzy();

                ret = true;

                liberateEndpoint(agent, pendingTask.getDelivery());
                
                if(!trivialPath) r_stepMap.deleteMoving(agent.getPath(), agent.id());

                _stepAstarAlgorithm astar;

                bool flag = astar.solve(r_stepMap, newAgentPath, pendingTask.getDelivery(), agent.id());

                if (!flag) {

                    try {
                        std::ostringstream stream;
                        stream << "delivery site path not found: " << pendingTask.getDelivery();
                        MAPD_EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;                        
                        r_stepMap.stepView(currentStep);
                        std::abort();
                    }

                }

            } else {

                liberateEndpoint(agent, pendingTask.getPickup());
                
                if(!trivialPath) {
                    
                    r_stepMap.deleteMoving(agent.getPath(), agent.id());
                    
                }

                _stepAstarAlgorithm astar;

                bool flag = astar.solve(r_stepMap, newAgentPath, pendingTask.getPickup(), agent.id());

                if (!flag) {
                    
                    for (int i = std::max<int>((int)currentStep - 10 ,0); i < currentStep; i++) {
                        
                        r_stepMap.stepView(i);                        

                    }
                    
                    std::cout << "////////////////" << std::endl;
                    
                    std::cout << "current step:" << std::endl;
                    
                    r_stepMap.stepView(currentStep);
                    
                    r_stepMap.free_agent_view();
                    r_stepMap.max_step_view();
                    
                    std::cout << "////////////////" << std::endl;
                    
                    for (int i = currentStep + 1; i < currentStep + 10; i++) {
                        
                        r_stepMap.stepView(i);                        

                    }
                    

                    try {
                        std::ostringstream stream;
                        stream << "pickup site path not found: " << pendingTask.getPickup();
                        MAPD_EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;
                        std::abort();
                    }

                }

            }      
            
        }
        
        
        
    } else {
        
        if(!trivialPath){

            return false;

        }
                
    }
    
    if (newAgentPath.isTrivial()) {

        _stepSite future = newAgentPath.currentSite();
        future.SetStep(future.GetStep() + 1);
        newAgentPath.progress(future);
        
    }
    
    

    agent.assignPath(newAgentPath);
    r_stepMap.setMoving(newAgentPath, agent.id());
    
    return ret;
    
}

bool _r_ga_token::updateAgentTaskPath_pickuping(_ga_agent& agent, int newTaskId) {

//    bool ret = false;

    _stepPath newAgentPath(agent.currentSite());

    const _task* currentTask = agent.getCurrentTask();
    
    if(currentTask == nullptr){
        
        try {
            std::ostringstream stream;
            stream << "no task assigned";
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
        
    }

    if (currentTask->id() == newTaskId) {

//        pendingTasks.erase(currentTask->id());
//        runningTasks.insert(std::pair<int, _task>(currentTask->id(), *currentTask));
//        assignTaskAgent.insert(std::pair<int, int>(currentTask->id(), agent.id()));
        
        pendingTasks.del(currentTask->id());
        runningTasks.add(currentTask->id(), *currentTask);
        assignTaskAgent.add(currentTask->id(), agent.id());

        agent.setStateBuzy();

//        ret = true;

        liberateEndpoint(agent, currentTask->getDelivery());

        _stepAstarAlgorithm astar;

        bool flag = astar.solve(r_stepMap, newAgentPath, currentTask->getDelivery(), agent.id());

        if (!flag) {

            try {
                std::ostringstream stream;
                stream << "delivery site path not found: " << currentTask->getDelivery();
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }

    } else { // different tasks
        
        
        return updateAgentTaskPath_pendingTask(agent, newTaskId, true);


    }

    if (newAgentPath.isTrivial()) {

        _stepSite future = agent.currentSite();
        future.SetStep(future.GetStep() + 1);
        newAgentPath.progress(future);

    }

    agent.assignPath(newAgentPath);
    r_stepMap.setMoving(newAgentPath, agent.id());
    
    return true;

}

bool _r_ga_token::updateAgentTaskPath_rest_pickuping(_ga_agent& agent, int newTaskId) {

    bool ret = false;

    _stepPath newAgentPath(agent.currentSite());

    const _task* currentTask = agent.getCurrentTask();
    
    if(currentTask == nullptr){
        
        try {
            std::ostringstream stream;
            stream << "no task assigned";
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
        
    }

    if (currentTask->id() == newTaskId) {

        liberateEndpoint(agent, currentTask->getPickup());

        _stepAstarAlgorithm astar;

        bool flag = astar.solve(r_stepMap, newAgentPath, currentTask->getPickup(), agent.id());

        if (!flag) {

            try {
                std::ostringstream stream;
                stream << "delivery site path not found: " << currentTask->getPickup();
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }

    } else { // different tasks
        
        return updateAgentTaskPath_pendingTask(agent, newTaskId, true);

    }

    if (newAgentPath.isTrivial()) {

        _stepSite future = agent.currentSite();
        future.SetStep(future.GetStep() + 1);
        newAgentPath.progress(future);

    }

    agent.assignPath(newAgentPath);
    r_stepMap.setMoving(newAgentPath, agent.id());

    return ret;

}


bool _r_ga_token::updateAgentTaskPath_going_to_rest_pickuping_to_pickuping(_ga_agent& agent, int newTaskId) {

    bool ret = false;

    const _task* currentTask = agent.getCurrentTask();
    
    if(currentTask == nullptr){
        
        try {
            std::ostringstream stream;
            stream << "no task assigned";
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
        
    }

    _stepAstarAlgorithm astar;

    _stepPath newAgentPath(agent.currentSite());

    if (newTaskId == currentTask->id()) {

//        runningTasks.insert(std::pair<int, _task>(currentTask->id(), *currentTask));
//        pendingTasks.erase(currentTask->id());
//        assignTaskAgent.insert(std::pair<int, int>(currentTask->id(), agent.id()));
        
        pendingTasks.del(currentTask->id());
        runningTasks.add(currentTask->id(), *currentTask);
        assignTaskAgent.add(currentTask->id(), agent.id());

        agent.setStateBuzy();
        
        ret = true;

        liberateEndpoint(agent, currentTask->getDelivery());
        
        r_stepMap.deleteMoving(agent.getPath(), agent.id());

        bool flag = astar.solve(r_stepMap, newAgentPath, currentTask->getDelivery(), agent.id());

        if (!flag) {
            
            for (int i = std::max<int>((int)currentStep - 10 ,0); i < currentStep; i++) {
                        
                r_stepMap.stepView(i);                        

            }

            std::cout << "////////////////" << std::endl;

            std::cout << "current step:" << std::endl;

            r_stepMap.stepView(currentStep);

            std::cout << "////////////////" << std::endl;

            for (int i = currentStep + 1; i < currentStep + 10; i++) {

                r_stepMap.stepView(i);                        

            }

            r_stepMap.free_agent_view();

            try {
                std::ostringstream stream;
                stream << "delivery site path not found: " << currentTask->getDelivery();
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }

    } else {
        
        return updateAgentTaskPath_pendingTask(agent, newTaskId, false);

    }

    if (newAgentPath.isTrivial()) {

        _stepSite future = agent.currentSite();
        future.SetStep(future.GetStep() + 1);
        newAgentPath.progress(future);

    }

    agent.assignPath(newAgentPath);
    r_stepMap.setMoving(newAgentPath, agent.id());

    return ret;

}

bool _r_ga_token::updateAgentTaskPath_delivering(_ga_agent& agent, int newTaskId) {

    bool ret = false;

    const _task* currentTask = agent.getCurrentTask();
    
    if(currentTask == nullptr){
        
        try {
            std::ostringstream stream;
            stream << "no task assigned";
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
        
    }

//    std::map<int, _task>::const_iterator currentTask_it = runningTasks.find(currentTask->id());
    
    if(runningTasks.has(currentTask->id())){

//    if (currentTask_it != runningTasks.end()) {
//
//        finishedTasks.insert(std::pair<int, _task>(currentTask_it->first, currentTask_it->second));
//        runningTasks.erase(currentTask_it);
        
        
        finishedTasks.add(currentTask->id(), *currentTask);
        runningTasks.del(currentTask->id());
        
        
        agent.setStateFree();
        agent.unassignTask();
        
    } else {

        try {
            std::ostringstream stream;
            stream << "running task id not found: " << currentTask->id();
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }

    }
    
    return updateAgentTaskPath_pendingTask(agent, newTaskId, true);

}

bool _r_ga_token::updateAgentTaskPath_rest_delivering(_ga_agent& agent) {

    _stepPath newAgentPath(agent.currentSite());
    
    const _task* currentTask = agent.getCurrentTask();
    
    if(currentTask == nullptr){
        
        try {
            std::ostringstream stream;
            stream << "no task assigned";
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
        
    }

//    std::map<int, _task>::const_iterator currentTask_it = runningTasks.find(currentTask->id());
    
    if(runningTasks.has(currentTask->id())){

//    if (currentTask_it != runningTasks.end()) {

        liberateEndpoint(agent, currentTask->getDelivery());

        _stepAstarAlgorithm astar;

        bool flag = astar.solve(r_stepMap, newAgentPath, currentTask->getDelivery(), agent.id());

        if (!flag) {

            try {
                std::ostringstream stream;
                stream << "delivery site path not found" << currentTask->getDelivery();
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }

        if (newAgentPath.isTrivial()) {

            _stepSite future = agent.currentSite();
            future.SetStep(future.GetStep() + 1);
            newAgentPath.progress(future);

        }

        agent.assignPath(newAgentPath);
        r_stepMap.setMoving(newAgentPath, agent.id());

    } else {

        try {
            std::ostringstream stream;
            stream << "running task id not found: " << currentTask->id();
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }

    }

    return false;

}

bool _r_ga_token::updateAgentTaskPath_going_to_rest_delivering_to_delivering(_ga_agent& agent, int newTaskId) {

    const _task* currentTask = agent.getCurrentTask();
    
    if(currentTask == nullptr){
        
        try {
            std::ostringstream stream;
            stream << "no task assigned";
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
        
    }

//    std::map<int, _task>::const_iterator currentTask_it = runningTasks.find(currentTask->id());
    
    if(runningTasks.has(currentTask->id())){

//    if (currentTask_it != runningTasks.end()) {

        runningTasks.del(currentTask->id());
        finishedTasks.add(currentTask->id(), *currentTask);
           
    } else {

        try {
            std::ostringstream stream;
            stream << "running task id not found: " << currentTask->id();
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }

    }
    
    return updateAgentTaskPath_pendingTask(agent, newTaskId, false);

}

void _r_ga_token::addPendingTask(const _task& task) {
    this->pendingTasks.add(task.id(), task);
    this->nonTaskEndpoints.del(task.getPickup().linearIndex(map.getColumn_size()));
    this->nonTaskEndpoints.del(task.getDelivery().linearIndex(map.getColumn_size()));
}

void _r_ga_token::listNonTaskEndpoints(const std::function<bool(const _site&) >& function)const {

//    for (auto pendpoint : nonTaskEndpoints) {
//
//        if (function(pendpoint.second))return;
//
//    }

    nonTaskEndpoints.list([&function](const std::pair<unsigned, _site> pair){
        
        return function(pair.second);        
        
    });
    
}

const _task* _r_ga_token::getPendingTaskById(int taskId) const {
    
    const _task ** ret = nullptr;
    
    pendingTasks.has_ptr(taskId, ret);

//    auto it = pendingTasks.find(taskId);
//
//    if (it != pendingTasks.end()) {
//
//        return &it->second;
//
//    }

    return *ret;

}

void _r_ga_token::listPendingTasks(const std::function<bool(unsigned, const _task&) >& function)const {

    unsigned index = 0;

//    for (auto &taskPair : pendingTasks) {
//
//        if (function(index++, taskPair.second))return;
//
//    }
    
    pendingTasks.list([&index, &function](const std::pair<unsigned, _task> pair){
        
        return function(index++, pair.second);        
        
    });

}
