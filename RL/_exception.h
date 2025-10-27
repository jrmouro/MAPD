/* 
 * File:   _exception.h
 * Author: ronaldo
 *
 * Created on 16 de outubro de 2024, 11:35
 */

#ifndef _EXCEPTION_H
#define _EXCEPTION_H

#define EXCEPTION(aMessage) __exception(aMessage, __FILE__, __LINE__) 

#include <exception>
#include <sstream>
#include <iostream>

class _exception {
public:
    
    _exception(const std::string& msg) : msg(msg) {}

    virtual const char* what() const throw () {
        return this->msg.c_str();
    }

private:
    const std::string msg;

};

inline void __exception(const std::string aMessage,
                        const char* fileName,
                        const std::size_t lineNumber){
   std::ostringstream stream;
   stream << "EXCEPTION: " << aMessage << " (" << fileName << ") -> " << lineNumber;
   throw _exception(stream.str());
}

#endif /* _EXCEPTION_H */

