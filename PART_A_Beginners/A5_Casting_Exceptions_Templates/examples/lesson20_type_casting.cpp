#include <iostream>
#include <memory>

class Animal {
public:
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void bark() const {
        std::cout << "Woof!\n";
    }
};

int main() {
    // 1. static_cast & floating-point division
    int a = 5;
    int b = 2;
    double truncated = a / b;
    double accurate = static_cast<double>(a) / b;
    std::cout << "5/2 truncated=" << truncated << ", accurate=" << accurate << '\n';

    double price = 99.99;
    int wholePrice = static_cast<int>(price);
    std::cout << "static_cast<int>(99.99)=" << wholePrice << '\n';

    // 2. dynamic_cast with polymorphic hierarchy
    std::unique_ptr<Animal> pet = std::make_unique<Dog>();
    if (Dog* dog = dynamic_cast<Dog*>(pet.get()); dog != nullptr) {
        dog->bark();
    }

    std::unique_ptr<Animal> genericAnimal = std::make_unique<Animal>();
    if (Dog* notADog = dynamic_cast<Dog*>(genericAnimal.get()); notADog == nullptr) {
        std::cout << "genericAnimal is not a Dog\n";
    }

    // 3. const_cast on a non-const underlying object
    int age = 25;
    const int* readOnly = &age;
    int* writable = const_cast<int*>(readOnly);
    *writable = 30;
    std::cout << "age after const_cast write: " << age << '\n';

    return 0;
}
