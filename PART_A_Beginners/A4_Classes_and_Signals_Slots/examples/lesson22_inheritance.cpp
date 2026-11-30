#include <iostream>
#include <memory>
#include <string>

class Animal {
protected:
    std::string name;

public:
    explicit Animal(const std::string& animalName) : name(animalName) {
        std::cout << "Animal constructor: " << name << '\n';
    }

    void eat() const {
        std::cout << name << " is eating\n";
    }

    virtual void makeSound() const {
        std::cout << "Some animal sound\n";
    }

    virtual ~Animal() {
        std::cout << "Animal destructor: " << name << '\n';
    }
};

class Dog : public Animal {
public:
    explicit Dog(const std::string& dogName) : Animal(dogName) {
        std::cout << "Dog constructor: " << name << '\n';
    }

    void bark() const {
        std::cout << name << " is barking\n";
    }

    void makeSound() const override {
        std::cout << name << " says Woof!\n";
    }

    ~Dog() override {
        std::cout << "Dog destructor: " << name << '\n';
    }
};

int main() {
    Dog dog("Bruno");
    dog.eat();
    dog.bark();

    Animal* animalPtr = &dog;
    animalPtr->makeSound(); // Runtime dispatch via virtual function

    // Deleting through a polymorphic base pointer safely runs ~Dog() then ~Animal()
    std::unique_ptr<Animal> heapDog = std::make_unique<Dog>("Rex");
    heapDog->makeSound();

    return 0;
}
