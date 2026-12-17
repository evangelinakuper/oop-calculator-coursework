#pragma once

#include "Operation.h"

#include <map>
#include <memory>

class OperationRegistry {
public:
    using Operations = std::map<char, std::unique_ptr<const Operation>>;

    void add(char symbol, std::unique_ptr<const Operation> operation);
    void replace(char symbol, std::unique_ptr<const Operation> operation);
    const Operation* find(char symbol) const;
    const Operations& entries() const;

private:
    Operations operations_;
};
