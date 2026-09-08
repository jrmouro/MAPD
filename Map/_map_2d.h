
/* 
 * File:   _map_2d.h
 * Author: ronaldo
 *
 * Created on 13 de dezembro de 2023, 10:32
 */

#ifndef _MAP_2D_H
#define _MAP_2D_H

#include <vector>
#include "Recoverable.h"
#include "_map_1d.h"

template<class T> class _map_1d;

template<class T>
class _map_2d  : public Recoverable{
public:
    
    _map_2d(unsigned size, unsigned gran, const T& value): 
        _map(size/gran, _map_1d<T>(gran, value)), 
        _updated(size/gran, false), 
        _gran(gran) {
    
            unsigned rest = size % gran;
            
            if(rest > 0){
                
                _map.push_back(_map_1d<T>(rest, value));
                _updated.push_back(false);
            }
            
    }

    _map_2d(const _map_2d<T>& other) :  
        _map(other._map), 
        _updated(other._updated), 
        _saved(other._saved), 
        _gran(other._gran) { }
       
    virtual ~_map_2d(){}    
    
    const T& get(unsigned row, unsigned column) const {
        
        if(row >= _map.size()){
                                
            try {
                std::ostringstream stream;
                stream << "row out of range";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        } else if(column >= _map[row].size()){
            
            try {
                std::ostringstream stream;
                stream << "colunm out of range";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
        return _map[row].get(column);
        
    }
    
    void set(unsigned row, unsigned column, const T& value){
        
        if(row >= _map.size()){
                                
            try {
                std::ostringstream stream;
                stream << "row out of range";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        } else if(column >= _map[row].size()){
            
            try {
                std::ostringstream stream;
                stream << "colunm out of range";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
        return _set(row, column, value);
        
    }
    
    virtual void unsave(){
        
        if(_saved){
        
            _saved = false;

            for (int i = 0; i < _updated.size(); i++) {

                if(_updated[i]) _map[i].unsave();

            }
        
        }

    }
    
    virtual void save(){
        
        if(!_saved){
        
            _saved = true;

            for (int i = 0; i < _updated.size(); i++) {

                _updated[i] = false;

            }
            
        }

    }
    
    virtual void restore(){  
        
        if(_saved){
            
            for (int i = 0; i < _updated.size(); i++) {
                
                if(_updated[i]) _map[i].restore();
                
            }
            
            _saved = false;
        
        }
    
    }
    
    unsigned gran() const {
        
        return _gran;
        
    }
    
    friend std::ostream& operator<<(std::ostream& os, const _map_2d<T>& obj) {
        
        
        for(auto const& elem: obj._map){
            
            os << elem;
            
        }
        
        return os;
        
    }

    
private:    
    
    std::vector<_map_1d<T>> _map;
    std::vector<bool> _updated;
    bool _saved = false;
    const unsigned _gran;
        
    void _set(unsigned row, unsigned column, const T& value){
        
        if(_saved && !_updated[row]){
            _map[row].save();
            _updated[row] = true;
        }
        
        _map[row].set(column, value);
        
    }
        
};

#endif /* _MAP_2D_H */

