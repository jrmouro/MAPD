/* 
 * File:   _identifiable.h
 * Author: ronaldo
 *
 * Created on 15 de outubro de 2024, 15:04
 */

#ifndef _IDENTIFIABLE_H
#define _IDENTIFIABLE_H

template <class ID>
class _identifiable {
public:
    virtual ID id() const = 0;
};

#endif /* _IDENTIFIABLE_H */

