
#ifndef READ_GRAPH6_H
#define READ_GRAPH6_H

#include "testing.h"
#include <string>
#include <cassert>

//Find the order of the graph associated with this string
constexpr int graph6N(const std::string_view& graph6String){
    if(graph6String[0] != 126){
        return graph6String[0] - 63;
    }
    int nr = graph6String[1] - 63;
    nr <<= 6;
    nr |= graph6String[2] - 63;
    nr <<= 6;
    nr |= graph6String[3] - 63;
    return nr;
}


template<typename GraphType, bool checkInput=test_mode>
void readGraph6(const std::string& graph6String, GraphType& graph, int order){
    int i = order < 63 ? 1 : 4;

    int x = 0; int y = 1;
    for(; i < graph6String.size(); ++i) {
        char c = graph6String[i] - 63;

        for (int j = 5; j >= 0; j--) {
            if (c & (1 << j)) {
                if constexpr (checkInput){
                    assert(x < order and y < order);
                }
                graph.makeAdjacent(x, y);
            }
            if (x + 1 < y) {
                x++;
            } else {
                y++;
                x = 0;
            }
        }
    }
    if constexpr (checkInput){
        assert(y >= order);
    }
}


template<typename GraphType>
void writeGraph6(const GraphType& graph, std::ostream& os = std::cout){
    if(graph.order() < 63){
        os << (char) (graph.order() + 63);
    }else{
        unsigned int n = graph.order();
        os << (char) (126);
        os << (char) ((n >> 12) + 63);
        os << (char) (((n >> 6) & 63U) + 63);
        os << (char) ((n & 63U) + 63);
    }

    unsigned char next = 0; int j = 5;
    for (int x = 1; x < graph.order(); ++x) {
        for (int y = 0; y < x; ++y) {
            if(graph[x][y]){
                next |= ((unsigned char) 1) << j;
            }
            j--;
            if(j < 0){
                os << (unsigned char) (next + 63);
                next = 0;
                j = 5;
            }
        }
    }
    if(j != 5){
        os << (unsigned char) (next + 63);
    }
}

#endif //READ_GRAPH6_H
