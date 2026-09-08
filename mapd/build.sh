#!/usr/bin/env bash
# Build script for the lean MAPD project (NP / TTP / SDT heuristics).
# RL and GA modules were removed. The energy-capacity checks were neutralized
# in the task selectors (agents are always energy-fit), matching the article,
# which has no energy constraint.
# Run from the mapd/ directory:  ./build.sh
set -e
cd "$(dirname "$0")"

SRCS="Circle.cpp Rectangle.cpp Render.cpp Shape.cpp Text.cpp _agent.cpp _agent_charging.cpp _agent_charging_CL.cpp _agent_dead.cpp _agent_energy_regime.cpp _agent_goingToCharging.cpp _agent_goingToCharging_CL.cpp _agent_goingToDelivery.cpp _agent_goingToDelivery_CL.cpp _agent_goingToPickup.cpp _agent_goingToPickup_CL.cpp _agent_goingToRest.cpp _agent_goingToRest_CL.cpp _agent_parked.cpp _agent_parked_CL.cpp _agent_state.cpp _astarAlgorithm.cpp _astarDistanceAlgorithm.cpp _chargingTaskToAgentAlgorithm.cpp _closerCooperatorAgentIndexerAlgorithm.cpp _closerEndpointIndexerAlgorithm.cpp _closerTaskIndexerAlgorithm.cpp _closerTaskIndexerThresholdAlgorithm.cpp _endpointIndexerAlgorithm.cpp _endpointsDistanceAlgorithm.cpp _endpointsPathAlgorithm.cpp _map.cpp _r_stepMap.cpp _selectBackwardChargingTaskToAgentAlgorithm.cpp _selectBackwardTaskToAgentAlgorithm.cpp _selectChargingEndpointToAgentAlgorithm.cpp _selectChargingTaskToAgentAlgorithm.cpp _selectChargingTaskToAgentThresholdAlgorithm.cpp _selectRestEndpointToAgentAlgorithm.cpp _selectTaskSwapToAgentAlgorithm.cpp _selectTaskToAgentAlgorithm.cpp _selectTaskToAgentThresholdAlgorithm.cpp _selectTrivialPathToAgentAlgorithm.cpp _siteBox.cpp _stepPath.cpp _stepPathAlgorithm.cpp _stepSiteBox.cpp _taskIndexerAlgorithm.cpp _taskToAgentAlgorithm.cpp _task_path.cpp _token.cpp _updateBackwardTaskToAgentAlgorithm.cpp _updateEndpointToAgentAlgorithm.cpp _updateTaskSwapToAgentAlgorithm.cpp _updateTaskToAgentAlgorithm.cpp _updateToAgentAlgorithm.cpp _updateTokenAlgorithms.cpp _updateTrivialPathToAgentAlgorithm.cpp main.cpp"

g++ -O2 -std=c++17 -w -I. -I.. $SRCS -o mapd \
    -lsfml-graphics -lsfml-window -lsfml-system

echo "built ./mapd  (run: ./mapd tp_small|tp_large [NP|TTP|SDT|*] [map_index])"
