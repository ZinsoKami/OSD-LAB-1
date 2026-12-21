#include "ValueIO.hpp"

template<typename T>
bool Set<T>::add(const T& value) {
    return tree.insert(value);
}

template<typename T>
bool Set<T>::remove(const T& value) {
    return tree.remove(value);
}

template<typename T>
bool Set<T>::contains(const T& value) const {
    return tree.contains(value);
}

template<typename T>
std::size_t Set<T>::getSize() const noexcept {
    return tree.getSize();
}

template<typename T>
bool Set<T>::isEmpty() const noexcept {
    return tree.isEmpty();
}

template<typename T>
void Set<T>::clear() noexcept {
    tree.clear();
}

template<typename T>
Set<T> Set<T>::unionWith(const Set& other) const {
    Set result = *this;
    other.tree.traverse("ЛКП", [&](const T& value) {
        result.add(value);
    });
    return result;
}

template<typename T>
Set<T> Set<T>::intersection(const Set& other) const {
    return where([&](const T& value) {
        return other.contains(value);
    });
}

template<typename T>
Set<T> Set<T>::difference(const Set& other) const {
    return where([&](const T& value) {
        return !other.contains(value);
    });
}

template<typename T>
bool Set<T>::isSubsetOf(const Set& other) const {
    if (getSize() > other.getSize()) return false;

    bool subset = true;
    tree.traverse("ЛКП", [&](const T& value) {
        if (subset && !other.contains(value)) {
            subset = false;
        }
    });
    return subset;
}

template<typename T>
bool Set<T>::operator==(const Set& other) const {
    return getSize() == other.getSize() && isSubsetOf(other);
}

template<typename T>
template<typename Function>
Set<T> Set<T>::map(Function transform) const {
    Set result;
    result.tree = tree.map(std::move(transform));
    return result;
}

template<typename T>
template<typename Predicate>
Set<T> Set<T>::where(Predicate keep) const {
    Set result;
    result.tree = tree.where(std::move(keep));
    return result;
}

template<typename T>
template<typename Function, typename R>
R Set<T>::reduce(Function combine, R accumulator) const {
    return tree.reduce(std::move(combine), std::move(accumulator));
}

template<typename T>
std::string Set<T>::toString() const {
    std::ostringstream out;
    out.precision(17);
    out << "{";
    bool first = true;
    tree.traverse("ЛКП", [&](const T& value) {
        if (!first) out << ", ";
        ValueIO::writeValue(out, value);
        first = false;
    });
    out << "}";
    return out.str();
}

template<typename T>
Set<T> Set<T>::fromString(const std::string& text) {
    std::istringstream in(text);
    Set result;
    in >> std::ws;
    if (in.get() != '{') throw std::invalid_argument("Expected opening brace");

    in >> std::ws;
    if (in.peek() != '}') {
        while (true) {
            result.add(ValueIO::readValue<T>(in, ",}"));
            in >> std::ws;
            if (in.peek() != ',') break;
            in.get();
            in >> std::ws;
        }
    }

    if (in.get() != '}') throw std::invalid_argument("Expected closing brace");
    in >> std::ws;
    if (!in.eof()) throw std::invalid_argument("Extra data after set");
    return result;
}
