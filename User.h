#ifndef UTCAB_USER_H
#define UTCAB_USER_H

#include <string>

class User {
public:
    User(std::string username, long long initialBalance, long long maxDebt);

    const std::string& username() const;
    long long balance() const;
    long long debt() const;
    long long maxDebt() const;

    bool canAfford(long long cost) const;
    void charge(long long amount);
    void pay(long long amount);

private:
    std::string username_;
    long long balance_;
    long long maxDebt_;
};

#endif