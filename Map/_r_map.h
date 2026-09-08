/* 
 * File:   _r_map.h
 * Author: ronaldo
 *
 * Created on 19 de dezembro de 2023, 17:20
 */

#ifndef _R_MAP_H
#define _R_MAP_H

#include <functional>
#include <map>
#include <iostream>
#include <vector>
#include "Recoverable.h"
#include "MapException.h"

template <class K, class T>
class _r_map : public Recoverable{
    
public:
    
    _r_map() { }
    
    _r_map(const _r_map<K, T>& other) :
    __map(other.__map), _save(other._save), _saved(other._saved) { }

    
    bool add(const K& key, const T& value) {
        
        bool flag = __map.insert(std::pair<K, T>(key, value)).second;
        
        if(_save && flag){
            
            _saved.push_back(std::pair<int, std::pair<K,T>>(1, std::pair<K,T>(key, value)));
            
        }
        
        return flag;

    }
    
    bool has(const K& key) const {
        
        return __map.find(key) != __map.end();
        
    }
    
    bool has(const K& key, T& type) const{
        
        auto it = __map.find(key);

        if (it != __map.end()) {
            
            type = it->second;
            
            return true;
            
        }
                        
        return false;
        
    }
    
    bool has_ptr(const K& key, const T ** type) const{
        
        auto it = __map.find(key);

        if (it != __map.end()) {
            
            *type = &it->second;
            
            return true;
            
        }
                        
        return false;
        
    }
    
    
    bool del(const K& key) {
        
        auto it = __map.find(key);

        if (it != __map.end()) {
            
            if(_save){
            
                _saved.push_back(std::pair<int, std::pair<K,T>>(-1, std::pair<K,T>(key, it->second)));

            }
            
            __map.erase(key);
            
            return true;
            
        }
        
        return false;

    }
    
    void set(const K& key, const T& value) {
        
        del(key);
        add(key, value);

    }

    const T& cget(const K& key)const {
        
        auto it = __map.find(key);

        if (it == __map.end()) {

            try {
                std::ostringstream stream;
                stream << "invalid key";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }
        
        return it->second;

    }
    
    T& get(const K& key) {
        
        auto it = __map.find(key);

        if (it == __map.end()) {

            try {
                std::ostringstream stream;
                stream << "invalid key";
                MAP_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            }

        }
        
        return it->second;

    }
    
    virtual ~_r_map(){ }
    
    virtual void unsave(){
                
        _save = false;      
        
    }

    virtual void save() {

        if (!_save) {

            _save = true;
            _saved.clear();
            

        }

    }

    virtual void restore() {

        if (_save) {
            
            for(auto it = _saved.crbegin(); it != _saved.crend(); it++){
                
                if(it->first < 0){
                    
                    __map.insert(std::pair<K,T>(it->second.first, it->second.second));
                    
                } else {
                    
                    __map.erase(it->second.first);
                    
                } 
                
            }
            
            _save = false;

        }

    }
    
    
    friend std::ostream& operator<<(std::ostream& os, const _r_map<K, T>& obj) {
        
        for (auto const & elem : obj.__map) {
            
            os << "<" << elem.first << "," << elem.second << ">, ";

        }

        
        return os;
        
    }
    
    
    void list(const std::function<bool(const std::pair<K,T>&)> function) const{
        
        for (auto const& elem : __map) {
            
            if(function(elem))return;

        }
        
    }
    
    unsigned size()const{
        return __map.size();
    }
    
    bool empty()const{
        return __map.empty();
    }

    
private:

    std::map<K, T> __map;
    bool _save = false;
    std::vector<std::pair<int,std::pair<K,T>>> _saved;
    
};

#endif /* _MAP_H */

