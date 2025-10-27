/* 
 * File:   _cloneable.h
 * Author: ronaldo
 *
 * Created on 19 de novembro de 2024, 15:08
 */

#ifndef _CLONEABLE_H
#define _CLONEABLE_H

class _cloneable {
public:
    virtual _cloneable* clone() const = 0;
    virtual ~_cloneable(){}

};

#endif /* _CLONEABLE_H */

