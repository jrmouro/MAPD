/* 
 * File:   _energy_charge.h
 * Author: ronaldo
 *
 * Created on 19 de setembro de 2023, 16:15
 */

#ifndef _ENERGY_CHARGE_H
#define _ENERGY_CHARGE_H

#include <vector>
#include <map>
#include <cmath>
#include <deque>

template<class CHARGE_UNIT>
class _energy_charge {
public:
    
    _energy_charge(
            CHARGE_UNIT current_level,
            CHARGE_UNIT minimum_level, 
            CHARGE_UNIT maximum_level,              
            CHARGE_UNIT charging, 
            CHARGE_UNIT consumption,
            CHARGE_UNIT cyclic_degradation_exponent,
            CHARGE_UNIT c_rate_degradation_exponent,
            CHARGE_UNIT scale_coefficient, 
            CHARGE_UNIT binSize) :
                minimum_level(minimum_level), 
                maximum_level(maximum_level), 
                current_level(current_level), 
                charging(charging), 
                consumption(consumption),
                cyclic_degradation_exponent(cyclic_degradation_exponent),
                c_rate_degradation_exponent(c_rate_degradation_exponent),
                scale_coefficient(scale_coefficient), 
                binSize(binSize){}

    _energy_charge(const _energy_charge<CHARGE_UNIT>& other) :
            minimum_level(other.minimum_level), 
            maximum_level(other.maximum_level), 
            current_level(other.current_level), 
            charging(other.charging), 
            consumption(other.consumption),
            cyclic_degradation_exponent(other.cyclic_degradation_exponent),
            c_rate_degradation_exponent(other.c_rate_degradation_exponent),
            scale_coefficient(other.scale_coefficient), 
            binSize(other.binSize),
            dod_dis_flag(other.dod_dis_flag),
            dod_ch_flag(other.dod_ch_flag),
            dod_serie(other.dod_serie),
            i_rms_serie(other.i_rms_serie),
            charging_count(other.charging_count),
            i_rms_count(other.i_rms_count),
            i_rms_acc(other.i_rms_acc){ }
               
    virtual void updateCurrentLevel(CHARGE_UNIT value){
        
        CHARGE_UNIT aux = _energy_charge<CHARGE_UNIT>::current_level - value;
        
        if(aux < _energy_charge<CHARGE_UNIT>::current_level){
            
            if(!dod_dis_flag){
            
                if(i_rms_count > 0)
                    i_rms_serie.push_back(std::sqrt(i_rms_acc/(CHARGE_UNIT)i_rms_count));
                else 
                    i_rms_serie.push_back(i_rms_acc);
                
                dod_serie.push_back(_energy_charge<CHARGE_UNIT>::current_level / _energy_charge<CHARGE_UNIT>::maximum_level);
                dod_dis_flag = true;
                dod_ch_flag = false;
                i_rms_acc = (value * value);//CHARGE_UNIT{};
                i_rms_count = 1;//0;

            } else { 
                
                i_rms_acc +=  (value * value);
                i_rms_count++;
                
            }
            
            if(aux >= minimum_level){
            
                consumption += value;

                current_level = aux;

            } else {

                consumption += (current_level - minimum_level);

                current_level = minimum_level;

            }
            
            
        } else if(aux > _energy_charge<CHARGE_UNIT>::current_level){
            
            if(!dod_ch_flag){
                
                if(i_rms_count > 0)
                    i_rms_serie.push_back(std::sqrt(i_rms_acc/(CHARGE_UNIT)i_rms_count));
                else 
                    i_rms_serie.push_back(i_rms_acc);
                
                dod_serie.push_back(_energy_charge<CHARGE_UNIT>::current_level / _energy_charge<CHARGE_UNIT>::maximum_level);
                dod_dis_flag = false;
                dod_ch_flag = true;
                charging_count++;
                i_rms_acc = (value * value);//CHARGE_UNIT{};
                i_rms_count = 1;//0;
                
            } else {
                
                i_rms_acc += (value * value);
                i_rms_count++;
                
            }
                        
            if(aux <= maximum_level){
            
                charging += -value;

                current_level = aux;

            } else {

                charging += -(maximum_level - current_level);

                current_level = maximum_level;

            }            
            
        }
            
    }
    
    virtual void cumulate(CHARGE_UNIT value) {
        
        updateCurrentLevel(-value);
        
    }
        
        
    bool isAtMaximumLevel()const{
        return maximum_level == current_level;
    }
    
    bool isAtMinimumLevel()const{
        return minimum_level == current_level;
    }
    
    void setCurrent_level(CHARGE_UNIT current_level) {
        this->current_level = current_level;
    }
    
    CHARGE_UNIT getResidue()const {
        return charging - consumption;
    }
            
    CHARGE_UNIT getCharging() const {
        return charging;
    }

    CHARGE_UNIT getConsumption() const {
        return consumption;
    }
    
    void setCharging(CHARGE_UNIT charging) {
        this->charging = charging;
    }

    void setConsumption(CHARGE_UNIT consumption) {
        this->consumption = consumption;
    }
    
    const std::vector<CHARGE_UNIT>& getDod_serie() const {
        return dod_serie;
    }
    
    CHARGE_UNIT getCurrent_level() const {
        return current_level;
    }

    const CHARGE_UNIT getMaximum_level() const {
        return maximum_level;
    }

    const CHARGE_UNIT getMinimum_level() const {
        return minimum_level;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const _energy_charge<CHARGE_UNIT>& obj) {
        
        os << "(" 
                << obj.minimum_level << ","
                << obj.current_level << ","
                << obj.maximum_level << ","
                << obj.charging << ","
                << obj.consumption << ") ";
        
        os << "dod:" << std::endl;
        
        for(auto dod: obj.dod_serie)
                os << dod << std::endl;
        
        os << "c_rate:" << std::endl;
        
        for(auto dod: obj.i_rms_serie)
                os << dod << std::endl;
        
//        os << "cycles:" << std::endl;
        
//        for(auto count: obj.count_cycles(0.01f))
//            std::cout << '(' << count.first << ", " << count.second << ')' << std::endl;
                
        
        
        
        return os;
        
    }

    CHARGE_UNIT getDegradation() const {
        
        CHARGE_UNIT ret = CHARGE_UNIT{};
        
                
        std::vector<CHARGE_UNIT> aux_dod_serie = dod_serie;
        
        aux_dod_serie.push_back(current_level/maximum_level);
        
        for (auto& cycle: extract_cycles(aux_dod_serie)){
            
            auto Ni = scale_coefficient * std::pow(cycle.range, -cyclic_degradation_exponent);
            
            
            CHARGE_UNIT c_rate = CHARGE_UNIT{};
            unsigned count = 0;
            for (int i = cycle.start_index + 1; i <= cycle.end_index && i < i_rms_serie.size(); i++) {
                
                c_rate += (i_rms_serie[i] / _energy_charge<CHARGE_UNIT>::maximum_level);
                count++;

            }
            
            if(cycle.end_index == i_rms_serie.size() && i_rms_count > 0){
                c_rate += std::sqrt(i_rms_acc/(CHARGE_UNIT)i_rms_count) / _energy_charge<CHARGE_UNIT>::maximum_level;
                count++;
            }
            
            c_rate = c_rate / count;
            
            ret += (cycle.count / (Ni * std::pow(c_rate, -c_rate_degradation_exponent)));
            
        }
                        
        return ret;
        
    }
    
    unsigned getCharging_count() const {
        return charging_count;
    }
    
protected:
        
    
    
private:
    
    const CHARGE_UNIT 
            minimum_level, 
            maximum_level, 
            cyclic_degradation_exponent,
            c_rate_degradation_exponent,//
            scale_coefficient, 
            binSize;
    
    CHARGE_UNIT current_level, charging, consumption, i_rms_acc = CHARGE_UNIT{};
    
    unsigned charging_count = 0, i_rms_count = 0;
    
    bool dod_dis_flag = false;
    bool dod_ch_flag = false;
    std::vector<CHARGE_UNIT> dod_serie, i_rms_serie;
    
    
//    CHARGE_UNIT c_rate(CHARGE_UNIT nominal_charge, CHARGE_UNIT current){
//        
//    }
    
    struct RF_Cycle {
        CHARGE_UNIT range;
        CHARGE_UNIT mean;
        CHARGE_UNIT count;
        long unsigned int start_index;
        long unsigned int end_index;
        
        friend std::ostream& operator<<(std::ostream& os, const RF_Cycle& obj) {
            os << "range: " << obj.range;
            os << " - mean: " << obj.mean;
            os << " - count: " << obj.count;
            os << " - start_index: " << obj.start_index;
            os << " - end_index: " << obj.end_index;
            return os;
        }
        
    };

    typedef std::map<CHARGE_UNIT, CHARGE_UNIT> RF_Counts;
    typedef std::vector<RF_Cycle> RF_Cycles;
   
    struct Reversal {
        long unsigned int index;
        CHARGE_UNIT value;
        
        friend std::ostream& operator<<(std::ostream& os, const Reversal& obj) {
            os << "index: " << obj.index;
            os << " - value: " << obj.value;
            return os;
        }
        
    };
    
    typedef std::deque<Reversal> Reversals;

    static Reversals reversals(const std::vector<CHARGE_UNIT>& dod_serie) {
        Reversals reversals;

        if (dod_serie.size() <= 2)
            return reversals;

        auto index = 0UL;
        auto x_last = dod_serie[0];
        auto x = dod_serie[1];

        reversals.push_back({ index, x_last });

        auto d_last = x - x_last;
        auto x_next = x;

        while (++index < dod_serie.size() - 1) {
            x_next = dod_serie[index + 1];
            if (x_next == x)
                continue;

            auto d_next = x_next - x;
            if (d_next * d_last < 0)
                reversals.push_back({ index, x });

            x_last = x;
            x = x_next;
            d_last = d_next;
        }

        if (dod_serie.size() > 2)
            reversals.push_back({ index, x_next });

//            std::cout << "Reversals" << std::endl;
//            for (typename Reversals::iterator it = reversals.begin(); it!=reversals.end(); ++it)
//                std::cout << *it << std::endl;
            
        return reversals;
        
    }
    
    RF_Cycles extract_cycles(const std::vector<CHARGE_UNIT>& dod_serie) const {
        RF_Cycles cycles;
        Reversals points;

        auto format_output = [] (typename Reversals::iterator it, float count) {
            auto i1 = it->index;
            auto x1 = it->value; ++it;
            auto i2 = it->index;
            auto x2 = it->value;
            auto rng = std::abs(x1 - x2);
            auto mean = (x1 + x2) / 2;
            return RF_Cycle { rng, mean, count, i1, i2 };
        };

        for (auto point: reversals(dod_serie)) {
            points.push_back(point);

            while (points.size() >= 3) {
                // Form ranges X and Y from the three most recent points
                auto end = points.end() - 1;
                auto x3 = end->value; --end;
                auto x2 = end->value; --end;
                auto x1 = end->value;

                auto X = std::abs(x3 - x2);
                auto Y = std::abs(x2 - x1);

                if (X < Y) {
                    // Read the next point
                    break;
                } else if (points.size() == 3) {
                    // Y contains the starting point
                    // Count Y as one-half cycle and discard the first point
                    cycles.push_back(format_output(points.begin(), 0.5));
                    points.pop_front();
                } else {
                    // Count Y as one cycle and discard the peak and the valley of Y
                    cycles.push_back(format_output(points.end() - 3, 1.0));
                    auto last = points.back();
                    points.pop_back();
                    points.pop_back();
                    points.pop_back();
                    points.push_back(last);
                }
            }
        }

        // Count the remaining ranges as one-half cycles
        while (points.size() > 1) {
            cycles.push_back(format_output(points.begin(), 0.5));
            points.pop_front();
        }
        
//        std::cout << "cycles" << std::endl;
//        for(auto &c: cycles)
//            std::cout << c << std::endl;

        return cycles;
        
    }

    

    RF_Counts count_cycles(const std::vector<CHARGE_UNIT>& dod_serie, CHARGE_UNIT binSize) const {
        
        RF_Counts counts;

        if (! std::isnan(binSize)) {
            auto nmax = 0.0;

            for (auto cycle: extract_cycles(dod_serie)) {
                auto n = std::ceil(cycle.range / binSize);
                if (n > nmax)
                    nmax = n;

                auto range = n * binSize;
                counts[range] += cycle.count;
            }

            for (auto n = 1; n < nmax; ++n) {
                auto range = n * binSize;
                counts.emplace(range, 0.0);
            }
        } else {
            for (auto cycle: extract_cycles(dod_serie)) {
                counts[cycle.range] += cycle.count;
            }
        }
        
//        std::cout << "counts" << std::endl;
//        for(auto p: counts){
//            std::cout << "++" << p.first << " - " << p.second << std::endl;
//        }

        return counts;
    }


    
    
};

#endif /* _ENERGY_CHARGE_H */

