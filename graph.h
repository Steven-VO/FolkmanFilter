
#ifndef FOLKMAN_GRAPH_H
#define FOLKMAN_GRAPH_H

#include "graph6.hpp"
#include <vector>



template<typename Set>
struct BitGraph{
    typedef int Vertex;
    typedef std::vector<Set> Arr;

    Arr adj;
    int order_f;

    typedef Set SetType;

    Set operator[] (Vertex v) const{
        return neighbours(v);
    }

    Set neighbours (Vertex v) const{
        return adj[v];
    }

    Set nonNeighbours (Vertex v) const{
        return adj[v].complementByXOR(order()) ^ Set::bitAt(v);
    }

    Set neighbours_up (Vertex v) const {
        return adj[v] & Set::fromRange(v);
    }

    bool areAdjacent (Vertex v, Vertex w) const {
        return adj[v][w];
    }


    void makeAdjacent(Vertex v, Vertex w) {
        adj[v].add(w);
        adj[w].add(v);
    }

    void makeNonAdjacent(Vertex v, Vertex w) {
        adj[v].remove(w);
        adj[w].remove(v);
    }


    explicit BitGraph(const std::string& graph6String): order_f(graph6N(graph6String)), adj(std::vector<Set>(graph6N(graph6String))){
        readGraph6<BitGraph, test_mode>(graph6String, *this, order_f);
    }

    //Create an empty graph of given order
    explicit BitGraph(int order): order_f(order), adj(std::vector<Set>(order, Set{})) {}

    int order() const{
        return order_f;
    }

    int size() const{
        int s = 0;
        for (Vertex v = 0; v < order(); ++v) {
            s += adj[v].popcount();
        }
        return s / 2;
    }

    BitGraph complementaryGraph() const{
        BitGraph<Set> g (order());
        for (int i = 0; i < order(); ++i) {
            g.adj[i] = adj[i].complementByXOR(order());
        }
        return g;
    }

};

#endif //FOLKMAN_GRAPH_H
