#include "_selectTaskToAgentThresholdAlgorithm.h"
#include "_token.h"
#include "_thresholdAlgorithm.h"

#include <limits>

#include "_taskPathToAgentAlgorithm.h"
#include "_taskIndexerAlgorithm.h"
#include "_selectInfo.h"

_selectTaskToAgentThresholdAlgorithm::_selectTaskToAgentThresholdAlgorithm(
        const _taskPathToAgentAlgorithm& taskPathToAgentAlgorithm,
        _taskIndexerAlgorithm& taskIndexerAlgorithm,
        float pickup_threshold,
        float delivery_threshold) :
_selectTaskToAgentAlgorithm(
taskPathToAgentAlgorithm,
taskIndexerAlgorithm),
pickup_threshold(pickup_threshold),
delivery_threshold(delivery_threshold) {
}

_selectTaskToAgentThresholdAlgorithm::_selectTaskToAgentThresholdAlgorithm(
        const _selectTaskToAgentThresholdAlgorithm& other) :
_selectTaskToAgentAlgorithm(other),
pickup_threshold(other.pickup_threshold),
delivery_threshold(other.delivery_threshold) {
}

void _selectTaskToAgentThresholdAlgorithm::setDelivery_threshold(float delivery_threshold) {
    this->delivery_threshold = delivery_threshold;
}

void _selectTaskToAgentThresholdAlgorithm::setPickup_threshold(float pickup_threshold) {
    this->pickup_threshold = pickup_threshold;
}

bool _selectTaskToAgentThresholdAlgorithm::solve(
        const _token& token,
        const _agent& agent,
        _task& selectedTask,
        _stepPath& selectedPath,
        _selectInfo& selectInfo) const {
    
    selectInfo = _selectInfo::noTask;

    _thresholdAlgorithm thresholdAlgorithm(token.getEndpointsPathAlgorithm());

    std::vector<_task> vtask;

    token.listPendingTasks([&vtask, &token, agent, this, &selectInfo](const _task & task) {

        this->taskIndexerAlgorithm.solve(token, task, agent, vtask);
        
        selectInfo = _selectInfo::allTaskObstructed;
        
        return false;

    });
    
    bool aux = false;
    _task auxTask;
    _stepPath auxPath;
    float best_dist = 0.0;

    for (const auto& task : vtask) {

        bool flag = true;

        token.listConstAgents([&task, &flag, &agent, this](const _agent& otherAgent) {

            if (otherAgent.id() != agent.id()) {

                if (otherAgent.goalSite().match(task.getPickup()) || otherAgent.goalSite().match(task.getDelivery())) {

                    flag = false;

                    return true;

                }

            }

            return false;

        });

        if (flag) {
            
            selectInfo = _selectInfo::unableCompleteAnyTask;

            selectedTask = task;
            
            _stepPath taskPath(selectedPath);

            _stepSite pickupSite, deliverySite;
            unsigned pickup_step = 0, delivery_step = 0;
            float pickupRate = .0, deliveryRate = .0;

            flag = taskPathToAgentAlgorithm.solve(token, agent, selectedTask, taskPath, pickupSite, deliverySite);

            if (flag) {
                
                pickup_step = pickupSite.GetStep() - taskPath.currentSite().GetStep();
                delivery_step = taskPath.goalSite().GetStep() - pickupSite.GetStep();
                
                flag = thresholdAlgorithm.solve(taskPath.currentSite(), selectedTask.getPickup(), pickup_step, pickup_threshold, pickupRate);
                
                flag = flag && thresholdAlgorithm.solve(selectedTask.getPickup(), selectedTask.getDelivery(), delivery_step, delivery_threshold, deliveryRate);
                
                if (flag) {

                    if (flag) {

                        //[energia neutralizada] flag = agent.isAbleToFulfillTaskPath(token.getMap(), selectedTask, taskPath);

                        if (flag) {
                            
                            taskPath.pop();
                            selectedPath.progress(taskPath);
                            
                            selectInfo = _selectInfo::selectedOneThresholdTask;

                            return true;

                        }

                    }

                }
                
            }            
            
            if(!aux){

                aux = true;
                auxTask = task;
                auxPath = taskPath;
                best_dist = pickupRate + deliveryRate;

            } else {
                
                float best_dist_aux = pickupRate + deliveryRate;
                
                if(best_dist_aux > best_dist){
                    
                    auxTask = task;
                    auxPath = taskPath;
                    best_dist = best_dist_aux;
                    
                }                

            }              
                

        }

    }
    
    if(aux){
        
        //[energia neutralizada] aux = agent.isAbleToFulfillTaskPath(token.getMap(), auxTask, auxPath);

        if (aux) {
            
            selectedTask = auxTask;

            auxPath.pop();
            selectedPath.progress(auxPath);
            
            selectInfo = _selectInfo::selectedOneTask;

            return true;

        } else {
            
            selectInfo = _selectInfo::unableCompleteAnyTask;
            
        }
        
    }

    return false;

}