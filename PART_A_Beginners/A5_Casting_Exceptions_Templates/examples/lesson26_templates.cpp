#include <iostream>
#include <string>

template <typename T>
T getMax(T a, T b) {
    return (a > b) ? a : b;
}

template <typename T1, typename T2>
auto getMaxMixed(T1 a, T2 b) {
    return (a > b) ? a : b;
}

template <typename T>
class Box {
private:
    T value;

public:
    explicit Box(T v) : value(v) {}

    T getValue() const {
        return value;
    }
};

template <typename T1, typename T2>
class Pair {
public:
    T1 first;
    T2 second;

    Pair(T1 a, T2 b) : first(a), second(b) {}
};

int main() {
    std::cout << "getMax(10, 20): " << getMax(10, 20) << '\n';
    std::cout << "getMax(2.5, 3.5): " << getMax(2.5, 3.5) << '\n';
    std::cout << "getMax('A', 'Z'): " << getMax('A', 'Z') << '\n';
    std::cout << "getMaxMixed(10, 20.5): " << getMaxMixed(10, 20.5) << '\n';

    Box<int> intBox(100);
    Box<double> doubleBox(25.5);
    Box<std::string> stringBox("Hello");

    std::cout << intBox.getValue() << ' '
              << doubleBox.getValue() << ' '
              << stringBox.getValue() << '\n';

    Pair<int, std::string> person(25, "Ganesh");
    std::cout << "Pair: " << person.first << " -> " << person.second << '\n';

    return 0;
}
