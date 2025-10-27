/* 
 * File:   _resetable.h
 * Author: ronaldo
 *
 * Created on 28 de novembro de 2024, 09:11
 */

#ifndef _RESETABLE_H
#define _RESETABLE_H

class _resetable {
public:
    
    virtual void reset() = 0;
    virtual ~_resetable(){}

};

#endif /* _RESETABLE_H */

