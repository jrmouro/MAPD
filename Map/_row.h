/* 
 * File:   _row.h
 * Author: ronaldo
 *
 * Created on 18 de dezembro de 2023, 16:40
 */

#ifndef _ROW_H
#define _ROW_H

#include "_map_2d.h"

template <class T>
class _row : public Recoverable{
public:
    
    _row(unsigned size, unsigned gran, const T& value):_map(size, gran, value){}
    
    _row(const _row<T>& other) : _map(other._map) { }
    
    virtual ~_row(){}
    
     const T& get(unsigned index)const{
         
        unsigned row = index / _map.gran();
        unsigned col = index % _map.gran();

        return _map.get(row, col);
        
    }
    
    void set(unsigned index, const T& value){
        
        unsigned row = index / _map.gran();
        unsigned col = index % _map.gran();
        
        _map.set(row, col, value);
        
    }
    
    virtual void unsave(){        
        _map.unsave();
    }
    
    virtual void save(){
        _map.save();
    }
    
    virtual void restore(){
        _map.restore();
    }
    
    
    friend std::ostream& operator<<(std::ostream& os, const _row<T>& obj) {
        
        os << obj._map;
        
        return os;
        
    }
        
    private:
        
        _map_2d<T> _map;
    
};

#endif /* _ROW_H */

