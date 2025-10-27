/* 
 * File:   _task_instance_generator.h
 * Author: ronaldo
 *
 * Created on 5 de dezembro de 2024, 13:51
 */

#ifndef _TASK_INSTANCE_GENERATOR_H
#define _TASK_INSTANCE_GENERATOR_H

#include <random>
#include <vector>
#include <fstream>
#include <sstream>
#include "MapdException.h"

class _task_instance_generator {
public:
    
    _task_instance_generator(const float rate) :  rate(rate) { }
    
    _task_instance_generator(const _task_instance_generator& other) :  rate(other.rate) { }
        
    void operator()(int seed, const std::string& orig, const std::string dest)const {
        
        std::default_random_engine generator (seed);
        std::uniform_real_distribution<float> distribution (0.0f,1.0f);
                
        std::ifstream readFile(orig);
        std::ofstream writeFile(dest);                 
        
        if(readFile.is_open()){
            
            if(writeFile.is_open()){
        
                std::string line;

                int ntask, last;

                getline(readFile, line);             
                std::stringstream(line) >> ntask;

                getline(readFile, line);
                std::stringstream(line) >> last;
                
                int count = 0;
                
                std::vector<int> va, vb, vc; 

                
                bool flag = false;
                
                while (true) {
                    
                    if(getline (readFile, line)){

                        int a, b, c, d, e;

                        std::stringstream(line) >> a >> b >> c >> d;
                        vb.push_back(b);
                        vc.push_back(c);
                        va.push_back(count);

                        if(distribution(generator) < rate){
                            count++;
                            flag = true;
                        } else {
                            flag = false;
                        }
                        
                    } else {
                        
                        if(flag) count--;

                        break;

                    }

                }
                
                writeFile << ntask << std::endl;
                writeFile << count + 1 << std::endl;        
                
                
                
                while(va.size() > 0){
                    
                    std::uniform_int_distribution<int> distribution_index( 0, va.size() - 1);
                    
                    int i = distribution_index(generator);
                    
                    writeFile << va[0] << "\t" << vb[i] << "\t" << vc[i] << "\t" << 0 << "\t" << 0 << std::endl;
                    
                    va.erase(va.begin());
                    vb.erase(vb.begin() + i);
                    vc.erase(vc.begin() + i);
                    
                }
                
//                for (int i = 0; i < ntask - 1; i++) {
//                    
//                    writeFile << va[i] << "\t" << vb[i] << "\t" << vc[i] << "\t" << 0 << "\t" << 0 << std::endl;
//
//                }


                writeFile.close();
            
            } else {
                
                try {
                    std::ostringstream stream;
                    stream << "destiny file not oppened: " << dest;
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                }
                
            }
            
            readFile.close();
        
        } else {
            
            try {
                std::ostringstream stream;
                stream << "origin file not found: " << orig;
                MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
        
        
        
    }
    
    virtual ~_task_instance_generator(){}
    
private:
    
    const float rate;

};

#endif /* _TASK_INSTANCE_GENERATOR_H */

