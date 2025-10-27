/* 
 * File:   _q_table.h
 * Author: ronaldo
 *
 * Created on 19 de novembro de 2024, 08:35
 */

#ifndef _Q_TABLE_H
#define _Q_TABLE_H

#include <functional>
#include <limits>
#include <iomanip>
#include <random>
#include <vector>
#include <map>
#include <fstream>

#include "_exception.h"

class _q_table {
public:
    
    _q_table(        
        unsigned nof_states,
        unsigned nof_actions,
        float initial_q_value = .0f) :
        table(
                std::vector<std::vector<float>>(
                    nof_states, 
                    std::vector<float>(
                        nof_actions, 
                        initial_q_value))){}
    
    _q_table(const _q_table& other) :
        table(other.table) { }

        
    virtual ~_q_table(){}
    
    unsigned nofStates() const{
        return table.size();
    }
    
    unsigned nof_actions()const{
        if(table.size() > 0)
            return table[0].size();
        return 0;
    }
    
    void listStateMaxAction(const std::function<bool(unsigned, unsigned)>& func) const {
        
        for (int i = 0; i < table.size(); i++) {
            
            float max = -std::numeric_limits<float>::max();  
            unsigned actionId;

            for (int j = 0; j < table[i].size(); j++) {

                if(table[i][j] > max){
                    max = table[i][j];
                    actionId = j;
                }

            }
            
            if(func(i, actionId)) break;

        }

    }
    
    unsigned getMaxActionId(unsigned stateId) const {
        
        if(stateId >= table.size()){
            
            try {
                std::ostringstream stream;
                stream << "invalid state id: " << stateId;
                stream << " size table is " << table.size();
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }  
            
        }
        
        float max = -std::numeric_limits<float>::infinity();  
        unsigned actionId;
        
        for (int i = 0; i < table[stateId].size(); i++) {
            
            if(table[stateId][i] > max){
                max = table[stateId][i];
                actionId = i;
            }

        }
  
        return actionId;
        
    }

    unsigned getRandomActionId(unsigned stateId, int seed) const {
        
        if(stateId >= table.size()){
            
            try {
                std::ostringstream stream;
                stream << "invalid state id: " << stateId;
                stream << " size table is " << table.size();
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }  
            
        }       
        
        
        std::default_random_engine generator (seed);
        std::uniform_int_distribution<int> distribution(0, table[stateId].size() - 1);
        unsigned index = distribution(generator);
        
        return index;
                
        
    }    
    
    float get(unsigned stateId, unsigned actionId) const {
        
        if(stateId >= table.size()){
            
            try {
                std::ostringstream stream;
                stream << "invalid state id: " << stateId;
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }  
            
        }       
        
        
        if(actionId >= table[stateId].size()){
            
            try {
                std::ostringstream stream;
                stream << "invalid action id: " << actionId;
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }  
            
        }
        
        return table[stateId][actionId];            
        
    }
    
    void set(unsigned stateId, unsigned actionId, float value) {
        
        if(stateId >= table.size()){
            
            try {
                std::ostringstream stream;
                stream << "invalid state id: " << stateId;
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }  
            
        }  
        
        if(actionId >= table[stateId].size()){
            
            try {
                std::ostringstream stream;
                stream << "invalid action id: " << actionId;
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }  
            
        }
            
        table[stateId][actionId] = value;  
        
    }
    
    friend bool load_q_table(std::string filename, _q_table** table_ptr){
        
        std::ifstream filestream(filename);

        if (filestream.is_open()) {

            std::string line;
            getline(filestream, line);

            unsigned nof_states, nof_actions;

            std::stringstream(line) >> nof_states >> nof_actions;

            *table_ptr = new _q_table(nof_states, nof_actions);

            for (int i = 0; i < nof_states; i++) {

                getline(filestream, line);
                std::stringstream ss(line);

                for (int j = 0; j < nof_actions; j++) {

                    float value;
                    ss >> value;

                    (*table_ptr)->table[i][j] = value;

                }

            }

            filestream.close();
            
            return true;

        }
        
        return false;
        
    }
    
    friend void save_q_table(const _q_table& qtable, std::string filename) {

        std::ofstream filestream (filename, std::ofstream::out);

        if (filestream.is_open()) {
            
            unsigned nof_states = qtable.table.size();
                        
            unsigned nof_actions = 0;

            if(nof_states > 0) nof_actions = qtable.table[0].size();

            filestream << nof_states << " " << nof_actions << std::endl;

            for (const auto& actions : qtable.table) {


                int i = 0;
                for (; i < nof_actions - 1; i++) {

                    filestream << actions[i] << " ";

                }

                filestream << actions[i] << std::endl;

            }
        
        
            filestream.close();

        } else {
            
            try {
                std::ostringstream stream;
                stream << "file is not created: " << filename;
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }

    }
    
    void joint(const _q_table& other){
        
        if(other.table.size() == table.size()){
            
            for (int i = 0; i < table.size(); i++) {
                
                if(table[i].size() == other.table[i].size()){
                
                    for (int j = 0; j < table[i].size(); j++) {

                        table[i][j] += other.table[i][j];

                    }
                
                } else {
                    
                    try {
                        std::ostringstream stream;
                        stream << "incompatible action setting size table: ";
                        stream << other.table[i].size() << " to " << table[i].size();
                        EXCEPTION(stream.str());
                    } catch (std::exception& e) {
                        std::cout << e.what() << std::endl;
                        std::abort();
                    }
                    
                }

            }
            
        } else {
            
            try {
                std::ostringstream stream;
                stream << "incompatible state size table: ";
                stream << other.table.size() << " to " << table.size();
                EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
    }
    
    friend std::ostream& operator<<(std::ostream& os, const _q_table& qtable) {
        
        unsigned nof_states = qtable.table.size();
                        
        unsigned nof_actions = 0;

        if(nof_states > 0) nof_actions = qtable.table[0].size();

        os << nof_states << " " << nof_actions << std::endl;

        for (const auto& actions : qtable.table) {
            
            
            int i = 0;
            for (; i < nof_actions - 1; i++) {
                
                os << actions[i] << " ";
                
            }

            os << actions[i] << std::endl;

        }
        
        return os;
        
    }
    
    
    

    
private:
    
    std::vector<std::vector<float>> table;
    
};


//_q_table* load_q_table(std::string filename){
//
//    std::ifstream filestream(filename);
//
//    if (filestream.is_open()) {
//
//        std::string line;
//        getline(filestream, line);
//
//        unsigned nof_states, nof_actions;
//
//        std::stringstream(line) >> nof_states >> nof_actions;
//
//        _q_table* qtable = new _q_table(nof_states, nof_actions);
//
//        for (int i = 0; i < nof_states; i++) {
//
//            getline(filestream, line);
//            std::stringstream ss(line);
//            
//            for (int j = 0; j < nof_actions; j++) {
//
//                float value;
//                ss >> value;
//
//                qtable->table[i][j] = value;
//
//            }
//
//        }
//
//        filestream.close();
//
//        return qtable;
//
//    }
//
//    return nullptr;
//
//}

#endif /* _Q_TABLE_H */

