/* 
 * File:   _cutrix.h
 * Author: ronaldo
 *
 * Created on 18 de dezembro de 2023, 17:32
 */

#ifndef _CUTRIX_H
#define _CUTRIX_H

#include "_matrix.h"

template <class T>
class _cutrix : public Recoverable{
public:
    
    _cutrix(unsigned nstep, unsigned nrow, unsigned srow, unsigned grow, const T& value):
        _map(nstep, _matrix<T>(nrow, srow, grow, value)),
        _updated(nstep, false){}
    
    _cutrix(const _cutrix<T>& other) : 
        _map(other._map),
        _updated(other._updated),
        _saved(other._saved){ }
    
    virtual ~_cutrix(){}
    
    const _matrix<T>& getMatrix(unsigned step)const{
         
        if(step >= _map.size()){
            
            try {
                std::ostringstream stream;
                stream << "step out of range";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }

        return _map.at(step);
        
    }
    
    const T& get(unsigned step, unsigned row, unsigned column) const {
         
        if(step >= _map.size()){
            
            try {
                std::ostringstream stream;
                stream << "step out of range";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }

        return _get(step, row, column);
        
    }
    
    void set(unsigned step, unsigned row, unsigned column, const T& value){
        
        if(step >= _map.size()){
            
            try {
                std::ostringstream stream;
                stream << "step out of range";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }
            
        }
        
        _set(step, row, column, value);
        
    }
    
    virtual void unsave(){  
        
        if(_saved){
            
            for (int i = 0; i < _updated.size(); i++) {
                
                if(_updated[i]) _map[i].unsave();
                
            }
            
            _saved = false;
        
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
    
    
    friend std::ostream& operator<<(std::ostream& os, const _cutrix<T>& obj) {
        
        for(auto const& elem: obj._map){
            
            os << elem << std::endl;
            
        }
        
        return os;
        
    }
    
private:
    
    std::vector<_matrix<T>> _map;
    std::vector<bool> _updated;
    bool _saved = false;
    
    const T& _get(unsigned step, unsigned row, unsigned column)const{
                 
        return _map[step].get(row, column);
        
    }
    
    void _set(unsigned step, unsigned row, unsigned column, const T& value){
        
        if(_saved && !_updated[step]){
            _map[step].save();
            _updated[step] = true;
        }
                        
        _map[step].set(row, column, value);
        
    }
    
};

#endif /* _CUTRIX_H */

