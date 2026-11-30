#include <iostream>

class Distance {
public:
    int meters;

    Distance operator+(const Distance& other) const {
        return Distance{meters + other.meters};
    }

    bool operator==(const Distance& other) const {
        return meters == other.meters;
    }

    friend std::ostream& operator<<(std::ostream& out, const Distance& distance) {
        out << distance.meters << " meters";
        return out;
    }
};

int main() {
    Distance d1{10};
    Distance d2{20};

    Distance d3 = d1 + d2;
    std::cout << "d3 = " << d3 << '\n';

    Distance d4{30};
    if (d3 == d4) {
        std::cout << "d3 and d4 are equal\n";
    }

    return 0;
}
