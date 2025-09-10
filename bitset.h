
#ifndef FOLKMAN_BITSET_H
#define FOLKMAN_BITSET_H

#include "testing.h"
#include <cstdint>
#include <array>
#include <mmintrin.h>
#include <vector>
#include <iostream>

template<int maxSize>
struct BitsetIterator;

template<int maxSize=64>
struct Bitset{
    typedef std::conditional_t<maxSize == 64, uint64_t, unsigned __int128> bitword;

    [[no_unique_address]]
    bitword w;

    static_assert(maxSize == 64 or maxSize == 128);

    constexpr static bitword bitAt(int i){
        return bitword{1} << i;
    }


    //Construct a bitset of which the first 'length' bits are set
    constexpr static Bitset bitRange(int length){
        return length == maxSize ? -1: bitAt(length) - 1;
    }

    //Construct a bitset of which a range of bits is set
    constexpr static Bitset bitRange(int startIncl, int stopExcl){
        return bitRange(stopExcl - startIncl) << startIncl;
    }

    //Construct a bitset for which all bits starting from 'startIncl' and higher are set
    constexpr static Bitset fromRange(int startIncl){
        return (~Bitset{}) << startIncl;
    }

    constexpr bool hasBit(int i) const{
        return (w & bitAt(i)) != bitword{0};
    }

    constexpr bool operator[](int i) const{
        return hasBit(i);
    }

    void addBit(int i){
        w |= bitAt(i);
    }

    void add(int i){
        addBit(i);
    }

    void removeBit(int i){
        w &= ~(bitAt(i));
    }

    void remove(int i){
        removeBit(i);
    }

    void toggleBit(int i){
        w ^= bitAt(i);
    }

    //Return the bits in range [0..n[ not present in this bitset
    constexpr Bitset complement(int n) const{
        return bitRange(n) & (~w);
    }

    //If you know this set is a subset of [0..n[
    constexpr Bitset complementByXOR(int n) const{
        return bitRange(n) ^ (*this);
    }

    constexpr Bitset without(int i){
        return Bitset(w & ~bitAt(i));
    }

    //--------weights------------------

    constexpr bool isEmpty() const{
        return w == bitword{0} ;
    }

    constexpr bool isNotEmpty() const{
        return !isEmpty();
    }

    constexpr int popcount() const{
        if constexpr(sizeof(bitword) == 16){
        return __builtin_popcountll(w) + __builtin_popcountll(w >> 64);;
        }else if constexpr(sizeof(bitword) == 4) {
            return __builtin_popcount(w);
        } else {
            return __builtin_popcountll(w);
        }
    }

    constexpr int size() const{
        return popcount();
    }

    /*
     * Check if the number of set bits in w is equal to a predefined number
     */
    constexpr bool hasWeight(int weight) const{
        return popcount() == weight;
    }

    /*
     * Check if the number of set bits in w is equal to a predefined constexpr number
     */
    template<int weight>
    constexpr bool hasWeight() const{
        static_assert(weight >= 0);

        if constexpr (weight == 0){
            return isEmpty();
        }else if constexpr (weight == 1){
            return (!(w & (w-1))) && w;
        }else{
            return hasWeight(weight);
        }
    }

    /*
     * Check if the number of set bits in w is at least a predefined number
     */
    template<int weight>
    constexpr bool hasAtLeastWeight() const{
        static_assert(weight >= 0);

        if constexpr (weight <= 0){
            return true;
        }else if constexpr (weight == 1) {
            return isNotEmpty();
        }else if constexpr (weight == 2) {
            return withoutLowest().isNotEmpty();
        }else{
            return popcount() >= weight;
        }
    }

    //Find the index of the first set bit in this bitset.  Undefined if the bitset is empty.
    constexpr int findFirstSetBit() const{
        if constexpr (maxSize <= 64) {
            return __builtin_ctzll(w);
        }else{
            return ((uint64_t) w) == (uint64_t) 0 ? 64 + __builtin_ctzll(w>>64) : __builtin_ctzll(w);
        }
    }

    //Return this bitset but with the lowest-order bit cleared
    constexpr Bitset withoutLowest() const{
        return w & (w - 1);
    }

    //Return the lowest-order bit (as a bitset) present in this bitset
    constexpr Bitset lowestOrderBit() const{
        return w ^ withoutLowest();
        //return w & (-w);
    }

    //Find first set bit, toggle it, and set argument to the index of this set bit.
    //Return whether this bitset was non-empty
    // if 'safe', prevents undefined (but ignored) behaviour at the cost of an extra branch
    template<bool safe= test_mode>
    bool consume_next_bit(int& index){
        bool cont = isNotEmpty();
        if constexpr (safe){
            if(!cont){return false;}
        }
        index = findFirstSetBit();
//        w ^= bitAt(index);
        w = withoutLowest().w;
        return cont;
    }

    constexpr BitsetIterator<maxSize> begin() const;
    constexpr static BitsetIterator<maxSize> end() ;

    //-----------Constructors-------------

    //Create a bitword from an array of the indices of all present bits
    template<typename T, unsigned long size, int i=size>
    constexpr static bitword bitWordFromArray(const std::array<T, size>& indices){
        static_assert(i >= 0);

        if constexpr (i == 0){
            return bitword{0};
        }else{
            return bitAt(indices[i-1]) | bitWordFromArray<T,size,i-1>(indices);
        }
    }


    constexpr Bitset(const bitword& word): w(word) {}
    constexpr Bitset(): w(bitword{0}){}

    explicit Bitset(const std::vector<int>& indices){
        w = (bitword) 0;
        for(int i: indices){w |= bitAt(i);}
    }

    template<typename T, unsigned long size>
    constexpr explicit Bitset(const std::array<T, size>& indices): w(bitWordFromArray(indices)) {}



    constexpr Bitset operator& (const Bitset& other) const{
        return Bitset(w & other.w);
    }

    constexpr void operator &= (const Bitset& other){
        w &= other.w;
    }

    constexpr Bitset operator| (const Bitset& other) const{
        return Bitset(w | other.w);
    }

    constexpr void operator |= (const Bitset& other){
        w |= other.w;
    }

    constexpr Bitset operator ^ (const Bitset& other) const{
        return Bitset(w ^ other.w);
    }

    constexpr void operator ^= (const Bitset& other){
        w ^= other.w;
    }

    constexpr Bitset operator~() const{
        return Bitset(~w);
    };

    constexpr bool operator==(const Bitset& other) const{
        return w == other.w;
    }

    constexpr bool operator!=(const Bitset& other) const{
        return w != other.w;
    }

    constexpr Bitset operator<< (int x) {
        return w << x;
    }


    //Make a bitset printable
    friend std::ostream& operator<<(std::ostream& os, const Bitset& set){
        for (int i = 0; i < maxSize; ++i) {
            if(set[i]){
                os << "1";
            }else{
                os << "0";
            }
        }
        return os;
    }
};

template<int maxSize=64>
struct BitsetIterator{
    Bitset<maxSize> current;

    constexpr bool operator != (const BitsetIterator& other) const{
        return current != other.current;
    }

    void operator++(){
        current = current.withoutLowest();
    }

    int operator*() const{
        return current.findFirstSetBit();
    }
};

template<int maxSize>
constexpr BitsetIterator<maxSize> Bitset<maxSize>::begin() const{
    return BitsetIterator<maxSize>{Bitset<maxSize>{*this}};
}

template<int maxSize>
constexpr BitsetIterator<maxSize> Bitset<maxSize>::end() {
    return BitsetIterator<maxSize>{Bitset<maxSize>{0}};
}

#endif //FOLKMAN_BITSET_H
