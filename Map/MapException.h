/* 
 * File:   MapException.h
 * Author: ronaldo
 *
 * Created on 14 de dezembro de 2023, 09:05
 */

#ifndef MAPEXCEPTION_H
#define MAPEXCEPTION_H

#define MAP_EXCEPTION(aMessage) map_exception(aMessage, __FILE__, __LINE__) 

#include <exception>
#include <sstream>
#include <iostream>

class MapException : public std::exception {
public:

    MapException(const std::string& msg) : msg(msg) {
    }

    virtual const char* what() const throw () {
        return this->msg.c_str();
    }

private:
    const std::string msg;
};



inline void map_exception(const std::string aMessage,
                        const char* fileName,
                        const std::size_t lineNumber)
{
   std::ostringstream stream;
   stream << "MAPD_EXCEPTION: " << aMessage << " (" << fileName << ") -> " << lineNumber;
   throw MapException(stream.str());
}

#endif /* MAPDEXCEPTION_H */