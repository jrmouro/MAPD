/* 
 * File:   env.h
 * Author: ronaldo
 *
 * Created on 24 de novembro de 2024, 10:33
 */

#ifndef ENV_H
#define ENV_H

#include <vector>
class agent;
class env {
public:
    env(unsigned size, unsigned goal):map(size, std::vector<int>(size, 0)), goal(goal){}
    env(const env& other) : map(other.map), goal(other.goal) {}
    virtual ~env(){}
private:
    friend agent;
    std::vector<std::vector<int>> map;
    const unsigned goal;
};

#endif /* ENV_H */

