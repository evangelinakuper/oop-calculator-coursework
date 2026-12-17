#include "OperationRegistry.h"

#include <cctype>
#include <stdexcept>
#include <utility>

void OperationRegistry::add(char symbol, std::unique_ptr<const Operation> operation) {
    if (!operation || !std::isgraph(static_cast<unsigned char>(symbol))) {
        throw std::invalid_argument("выберите видимый знак или латинскую букву");
    }
    if (symbol >= '0' && symbol <= '4') {
        throw std::invalid_argument("этот знак занят командой меню");
    }
    if (!operations_.try_emplace(symbol, std::move(operation)).second) {
        throw std::invalid_argument("операция с таким знаком уже зарегистрирована");
    }
}

void OperationRegistry::replace(char symbol, std::unique_ptr<const Operation> operation) {
    const auto entry = operations_.find(symbol);
    if (!operation || entry == operations_.end()) {
        throw std::invalid_argument("операция для замены не найдена");
    }
    entry->second = std::move(operation);
}

const Operation* OperationRegistry::find(char symbol) const {
    const auto entry = operations_.find(symbol);
    return entry == operations_.end() ? nullptr : entry->second.get();
}

const OperationRegistry::Operations& OperationRegistry::entries() const {
    return operations_;
}
