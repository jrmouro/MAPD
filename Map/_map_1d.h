/* 
 * File:   _map_1d.h
 * Author: ronaldo
 *
 * Created on 13 de dezembro de 2023, 10:33
 */

#ifndef _MAP_1D_H
#define _MAP_1D_H
#include <vector>
#include <iostream>
#include "Recoverable.h"
#include "MapException.h"

template <class T> class _map_2d;

template <class T>
class _map_1d : public Recoverable {
public:

    _map_1d(unsigned size, const T& empty_value) :
    _map(size, empty_value) {}

    _map_1d(const _map_1d<T>& other) :
    _map(other._map){
    
        if(other._save != nullptr){
            
            _save = new std::vector<T>(*other._save);
            
        }
    
    }

    virtual ~_map_1d() {
    
        if (_save != nullptr) {

            _save = nullptr;

        }
        
    }

    void set(unsigned index, const T& value) {

        if (index < _map.size()) {

            _map[index] = value;

        } else {

            try {
                std::ostringstream stream;
                stream << "index out of range";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }

    }

    const T& get(unsigned int index) const {

        if (index >= _map.size()) {

            try {
                std::ostringstream stream;
                stream << "index out of range";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }

        return _map[index];

    }
            
    virtual void unsave(){
        
        if (_save != nullptr) {

            delete _save;
            _save = nullptr;

        }
        
    }

    virtual void save() {

        if (_save == nullptr) {

            _save = new std::vector<T>(_map);

        }

    }

    virtual void restore() {

        if (_save != nullptr) {

            _map = *_save;
            delete _save;
            _save = nullptr;

        }

    }

    friend std::ostream& operator<<(std::ostream& os, const _map_1d<T>& obj) {

        for (auto const& elem : obj._map) {

            os << elem << " ";

        }


        return os;
    }
    
    unsigned size()const{
        
        return _map.size();
        
    }

private:

    std::vector<T> _map, *_save = nullptr;
   
};

#endif /* _MAP_1D_H */

