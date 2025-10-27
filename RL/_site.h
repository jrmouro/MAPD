/* 
 * File:   _site.h
 * Author: ronaldo
 *
 * Created on 16 de janeiro de 2025, 08:56
 */

#ifndef _SITE_H
#define _SITE_H

class _site {
public:
    
    _site(unsigned x = 0, unsigned y = 0) :
    x(x), y(y) { }

    _site(const _site& other) :
    x(other.x), y(other.y) { }
    
    virtual ~_site(){}
    
    const unsigned GetX() const {
        return x;
    }

    const unsigned GetY() const {
        return y;
    }
    
    void SetX(unsigned x) {
        this->x = x;
    }

    void SetY(unsigned y) {
        this->y = y;
    }

private:
    
    unsigned x, y;
    
};

#endif /* _SITE_H */

