#include "User.h"
#include <algorithm>
#include <utility>

User::User(std::string username, long long initialBalance, long long maxDebt)
    : username_(std::move(username)), balance_(initialBalance), maxDebt_(maxDebt) {}

const std::string& User::username() const { return username_; }
long long User::balance() const { return std::max(0LL, balance_); }
long long User::debt() const { return std::max(0LL, -balance_); }
long long User::maxDebt() const { return maxDebt_; }

bool User::canAfford(long long cost) const {
    return balance_ - cost >= -maxDebt_;
}

void User::charge(long long amount) {
    balance_ += amount;
}

void User::pay(long long amount) {
    balance_ -= amount;
}