/* 
 * File:   _d_stepMap.h
 * Author: ronaldo
 *
 * Created on 28 de dezembro de 2023, 15:14
 */

#ifndef _D_STEPMAP_H
#define _D_STEPMAP_H

#include "_env_map.h"
#include "MapdException.h"
#include <vector>
#include <climits>
#include "_stepSite.h"

class _d_stepMap : public _env_map{
public:
    
    class StepColumn{
        
    public:
        
        StepColumn(unsigned max_size, int initial_value) :   
            max_size(max_size){ }
            
            
        void setAllFromIndex(unsigned index, int from, int to){
            
            for (int i = index; i < colunm.size(); i++) {
                
                if(colunm[i] == from) colunm[i] = to;

            }

        }
        
        void set(unsigned index, int value, int inter){
            
            resizeTo(index, inter);
            
            colunm[index] = value;
            
        }
        
        int get(unsigned index) const {
            
            if(index >= colunm.size()){
                
                try {
                    std::ostringstream stream;
                    stream << "invalid index";
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                }
                
            }
            
            return colunm[index];
            
        }
        
        void reduce(unsigned n = 1){
            
            for (int i = 0; i < n && colunm.size() > 0; i++) {
                
                colunm.erase(colunm.begin());

            }
           
        }
                
        const unsigned getSize()const{
            
            return colunm.size();
            
        }
        
        const unsigned getMax_size() const {
            return max_size;
        }
        
        const int last() const{
            
            if(colunm.empty()){
                
                try {
                    std::ostringstream stream;
                    stream << "empty";
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                }
                
            }
            
            return colunm.back();
            
        }

        virtual ~StepColumn(){}
        
    private:
        
        std::vector<int> colunm;
        const unsigned max_size;
        
        void resizeTo(unsigned index, int inter){
            
            if(max_size > index ){
            
                int diff = colunm.size() - index;

                if(diff < 1){

                    colunm.resize(
                            std::min<unsigned>( 
                                std::max<unsigned>(1, colunm.size() * 2), 
                                max_size), 
                            inter);

                } 
            
            } else {
                                
                try {
                    std::ostringstream stream;
                    stream << "invalid index";
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                }
                                
            }
            
        }
        
    };
    
    enum NodeType{
        blockedNode = -2,//patern
        freeNode = -1
    };
    
    enum EdgeType{
        blockedEdge = -2,//patern
        freeEdge = -1
    };
    
    _d_stepMap(unsigned step_size, unsigned row_size, unsigned colunm_size): 
        nodes(row_size, std::vector<StepColumn>(colunm_size, StepColumn(step_size, NodeType::freeNode))),
        row_edge(row_size, std::vector<StepColumn>(colunm_size - 1, StepColumn(step_size, EdgeType::freeEdge))),
        colunm_edge(row_size - 1, std::vector<StepColumn>(colunm_size, StepColumn(step_size, EdgeType::freeEdge))),
        step_size(step_size),row_size(row_size),colunm_size(colunm_size){}
        
    
    virtual ~_d_stepMap(){}
    
private:
    
    std::vector<std::vector<StepColumn>> nodes, row_edge, colunm_edge;
    const unsigned step_size, row_size, colunm_size;
    
    bool isPathDefinitelyFree(unsigned step, unsigned row, unsigned column, int type) const {
       
        checkRowColunm(step, row, column);
        
        int t = nodes[row][column].last();
        
        return (t == NodeType::freeNode || t == type);
        
    }
    
         
    void setRowEdgeType(unsigned step, unsigned row, unsigned column, int type) {

        int _size_colunm = colunm_size - 1;
        
        if (_size_colunm > 1 && step < step_size && row < row_size && column < _size_colunm)
            this->row_edge[row][column].set(step, type, EdgeType::freeEdge);

    }
    
    int getRowEdgeType(unsigned step, unsigned row, unsigned column) const{

        int _size_colunm = colunm_size - 1;
        
        if (_size_colunm > 1 && step < step_size && row < row_size && column < _size_colunm)
            return this->row_edge[row][column].get(step);
        
        return INT_MAX;

    }
    
    void setColunmEdgeType(unsigned step, unsigned row, unsigned column, int type) {

        int _size_row = row_size - 1;
        
        if (_size_row > 1 && step < step_size && row < _size_row && column < colunm_size)
            this->colunm_edge[column][row].set(step, type, EdgeType::freeEdge);

    }
    
    int getColunmEdgeType(unsigned step, unsigned row, unsigned column) const {

        int _size_row = row_size - 1;
        
        if (_size_row > 1 && step < step_size && row < _size_row && column < colunm_size)
            return this->colunm_edge[column][row].get(step);
        
        return INT_MAX;

    }
    
    int edgeType(const _stepSite& s, const _stepSite& g) const{
        
        int diff = (int)g.GetStep() - (int)s.GetStep();
        
        if(diff == 1 && s.GetStep() < step_size && g.GetStep() < step_size){
            
            bool sameRow = s.GetRow() == g.GetRow();
            bool sameColunm = s.GetColunm() == g.GetColunm();
        
            if(sameRow && sameColunm) return EdgeType::freeEdge;
            
            if(sameRow){
                
                diff = std::abs((int)s.GetColunm() - (int)g.GetColunm());
                
                if(diff == 1){
                    
                    unsigned col = std::min<unsigned>(s.GetColunm(), g.GetColunm());
                    
                    
                    return getRowEdgeType(s.GetStep(), s.GetRow(), col);
                    
                }

            } else if(sameColunm){
                
                diff = std::abs((int)s.GetRow() - (int)g.GetRow());
                
                if(diff == 1){
                    
                    unsigned row = std::min<unsigned>(s.GetRow(), g.GetRow());
                    
                    return getColunmEdgeType(s.GetStep(), row, s.GetColunm());
                    
                }

            } 
            
        } 
            
        try {
            std::ostringstream stream;
            stream << "invalid sites path";
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
            
        return INT_MAX;
                
    }
    
    bool hasPath(const _stepSite& s, const _stepSite& g) const{
        
        auto edgeType = this->edgeType(s, g);
        
        return edgeType == EdgeType::freeEdge;
        
    }
    
    void setEdgeType(unsigned step, const _site& s1, const _site& s2, int type){
        
        if(step < step_size){
        
            if(s1.GetRow() == s2.GetRow()){
                
                int diff = std::abs((int)s1.GetColunm() - (int)s2.GetColunm());
                
                if(diff == 1){
                    
                    unsigned col = std::min<unsigned>(s1.GetColunm(), s2.GetColunm());
                    
                    setRowEdgeType(step, s1.GetRow(), col, type);
                    
                }
                
                return;

            }else if(s1.GetColunm() == s2.GetColunm()){
                
                int diff = std::abs((int)s1.GetRow() - (int)s2.GetRow());
                
                if(diff == 1){
                    
                    unsigned row = std::min<unsigned>(s1.GetRow(), s2.GetRow());
                    
                    setColunmEdgeType(step, row, s1.GetColunm(), type);
                    
                }
                
                return;

            } 
            
        }
        
        try {
            std::ostringstream stream;
            stream << "invalid edge";
            MAPD_EXCEPTION(stream.str());
        } catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            std::abort();
        }
        
    }

    void setNodeType(unsigned step, unsigned row, unsigned column, int type) {

        if (step < step_size && row < row_size && column < colunm_size){
            
            nodes[row][column].set(step, type, NodeType::freeNode);
            
        }

    }
    
    void setNodeType(const _stepSite& site, int type) {
        
        setNodeType(site.GetStep(), site.GetRow(), site.GetColunm(), type);

    }
    
    void checkRowColunm(unsigned step, unsigned row, unsigned column)const{
        
        if(step < step_size){
        
                if (row < row_size){

                    if(column < colunm_size){

                        return;

                    } else {

                        try {
                            std::ostringstream stream;
                            stream << "invalid colunm: " << column;
                            MAPD_EXCEPTION(stream.str());
                        } catch (std::exception& e) {
                            std::cout << e.what() << std::endl;
                            std::abort();
                        }

                    }

                }

                try {
                    std::ostringstream stream;
                    stream << "invalid row: " << row;
                    MAPD_EXCEPTION(stream.str());
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                    std::abort();
                } 
                
        } else {
            
            try {
            std::ostringstream stream;
            stream << "invalid step: " << step;
            MAPD_EXCEPTION(stream.str());
            } catch (std::exception& e) {
                std::cout << e.what() << std::endl;
                std::abort();
            } 
            
        }
        
    }
    
   
    
    
    
    void setTypesFrom(unsigned fromStep, unsigned row, unsigned column, int from,  int to) {

        checkRowColunm(fromStep, row, column);
        
        nodes[row][column].setAllFromIndex(fromStep, from, to);
        
    }
     
//    bool isFreeToType(const _stepSite& site, int type)const{
//        
//        unsigned index = site.GetRow() * colunm_size + site.GetColunm();
//        
//        int nodotype = free_type[index];
//                
//        if(nodotype == NodeType::freeNode || site.GetStep() < step_size[index]){
//            
//            unsigned nodes_index = site.GetStep() * nodes_product + index;
//            
//            nodotype = this->nodes[nodes_index];             
//            
//        }
//        
//        return nodotype == NodeType::freeNode || nodotype == type;
//        
//    }
        
    friend std::ostream& operator<<(std::ostream& os, const _d_stepMap& obj) {
        
        os << "step_size: " << obj.step_size << std::endl;
        os << "row_size: " << obj.row_size << std::endl;
        os << "colunm_size: " << obj.colunm_size << std::endl;
        
        for (unsigned s = 0; s < obj.step_size; s++) {
            
            os << "step: " << s << std::endl;

            for (unsigned r = 0; r < obj.row_size; r++) {

                for (unsigned c = 0; c < obj.colunm_size; c++) {

                    auto p = obj.nodes[s * obj.nodes_product + r * obj.colunm_size + c];

                    if (p == -1) {
                        os << ".";
                    } else if (p == -2) {
                        os << "X";
                    } else {
                        os << "r";
                    }

                }

                os << std::endl;

            }
            
            os << std::endl;
        
        }

        return os;

    }

};

#endif /* _D_STEPMAP_H */

