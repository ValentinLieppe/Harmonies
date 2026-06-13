#ifndef HEX_H
#define HEX_H

#include <iostream>

class Hex {
private:
    int q_ = 0, r_ = 0, s_ = 0;
    
public:

    Hex(int q=0, int r=0, int s=0) : q_(q), r_(r), s_(s) {
        if (q_ + r_ + s_ != 0) {
            throw std::invalid_argument("Hex invalide");
        }
    }
    
    ~Hex() = default;
    
    int getQ() const { return q_; }
    int getR() const { return r_; }
    int getS() const { return s_; }
    Hex getPosition() const { return *this; }

    bool operator<(const Hex& other) const {
        if (q_ != other.getQ()) return q_ < other.getQ();
        if (r_ != other.getR()) return r_ < other.getR();
        return s_ < other.getS();
    }

    Hex operator+(const Hex& other) const {
        return Hex(q_ + other.getQ(), r_ + other.getR(), s_ + other.getS());
    }
    
    bool operator==(const Hex& other) const {
        return q_==other.getQ() && r_==other.getR() && s_==other.getS();
    }
};
#endif  // HEX_H
