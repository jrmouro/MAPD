/* 
 * File:   Recoverable.h
 * Author: ronaldo
 *
 * Created on 13 de dezembro de 2023, 11:05
 */

#ifndef RECOVERABLE_H
#define RECOVERABLE_H

class Recoverable {
public:
    
    virtual void save() = 0;
    virtual void unsave() = 0;
    virtual void restore() = 0;

};

#endif /* RECOVERABLE_H */

