/* 
 * File:   _matrix.h
 * Author: ronaldo
 *
 * Created on 18 de dezembro de 2023, 17:12
 */

#ifndef _MATRIX_H
#define _MATRIX_H

#include "_row.h"

template <class T>
class _matrix  : public Recoverable{
    
public:
    
    _matrix(unsigned nrow, unsigned srow, unsigned grow, const T& value):
        _map(nrow, _row<T>(srow, grow, value)),
        _updated(nrow, false){}
    
    _matrix(const _matrix<T>& other) : 
        _map(other._map), 
        _updated(other._updated),
        _saved(other._saved){}
    
    virtual ~_matrix(){}
    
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
            
        }

        return _get(row, column);
        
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
            
        }
        
        _set(row, column, value);
        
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
    
    
    friend std::ostream& operator<<(std::ostream& os, const _matrix<T>& obj) {
        
        for(auto const& elem: obj._map){
            
            os << elem << std::endl;
            
        }
        
        return os;
    }
    
private:
    
    std::vector<_row<T>> _map;
    std::vector<bool> _updated;
    bool _saved = false;
        
    const T& _get(unsigned row, unsigned column)const{
         
        return _map[row].get(column);
        
    }
    
    void _set(unsigned row, unsigned column, const T& value){
        
        
        if(_saved && !_updated[row]){
            _map[row].save();
            _updated[row] = true;
        }
                        
        _map[row].set(column, value);
        
    }
    
};

#endif /* _MATRIX_H */

