#include <iostream>
#include <memory>
#include <utility>

class Notification {
public:
    virtual void send() const = 0;
    virtual ~Notification() = default;
};

class EmailNotification : public Notification {
public:
    void send() const override {
        std::cout << "Sending Email\n";
    }
};

class SMSNotification : public Notification {
public:
    void send() const override {
        std::cout << "Sending SMS\n";
    }
};

class User {
private:
    std::unique_ptr<Notification> notification;

public:
    void setNotification(std::unique_ptr<Notification> method) {
        notification = std::move(method);
    }

    void notify() const {
        if (notification) {
            notification->send();
        }
    }
};

int main() {
    User user;

    user.setNotification(std::make_unique<EmailNotification>());
    user.notify();

    user.setNotification(std::make_unique<SMSNotification>());
    user.notify();

    return 0;
}
