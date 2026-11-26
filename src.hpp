#ifndef SRC_HPP
#define SRC_HPP

#include <cstddef>
#include <iostream>
#include <utility>

struct Permutation {
    int* mapping;
    size_t size;

    Permutation(size_t size) : mapping(new int[size]), size(size) {
        for (size_t i = 0; i < size; ++i) mapping[i] = static_cast<int>(i);
    }

    Permutation(const int* mapping, size_t size)
        : mapping(new int[size]), size(size) {
        for (size_t i = 0; i < size; ++i) this->mapping[i] = mapping[i];
    }

    Permutation(const Permutation& other) : Permutation(other.mapping, other.size) {}

    Permutation(Permutation&& other) noexcept : mapping(other.mapping), size(other.size) {
        other.mapping = nullptr;
        other.size = 0;
    }

    Permutation& operator=(Permutation other) {
        std::swap(mapping, other.mapping);
        std::swap(size, other.size);
        return *this;
    }

    ~Permutation() { delete[] mapping; }

    void apply(int* permutation) const {
        int* result = new int[size];
        for (size_t i = 0; i < size; ++i) result[i] = permutation[mapping[i]];
        for (size_t i = 0; i < size; ++i) permutation[i] = result[i];
        delete[] result;
    }

    Permutation operator*(const Permutation& other) const {
        Permutation result(size);
        // Applying this first, then other, reads the original at mapping[other[i]].
        for (size_t i = 0; i < size; ++i) result.mapping[i] = mapping[other.mapping[i]];
        return result;
    }

    Permutation inverse() const {
        Permutation result(size);
        for (size_t i = 0; i < size; ++i) result.mapping[mapping[i]] = static_cast<int>(i);
        return result;
    }

    friend std::ostream& operator<<(std::ostream& os, const Permutation& p) {
        os << "[";
        for (size_t i = 0; i < p.size; ++i) {
            os << p.mapping[i];
            if (i < p.size - 1) os << " ";
        }
        return os << "]";
    }
};

struct Transposition {
    int a, b;

    Transposition() : a(0), b(0) {}
    Transposition(int a, int b) : a(a), b(b) {}

    void apply(int* permutation, size_t size) const {
        (void)size;
        if (a != b) std::swap(permutation[a], permutation[b]);
    }

    friend std::ostream& operator<<(std::ostream& os, const Transposition& t) {
        return os << "{" << t.a << " " << t.b << "}";
    }

    Permutation toPermutation(size_t size) const {
        Permutation result(size);
        apply(result.mapping, size);
        return result;
    }
};

struct Cycle {
    int* elements;
    size_t size;

    Cycle(const int* elements, size_t size) : elements(new int[size]), size(size) {
        for (size_t i = 0; i < size; ++i) this->elements[i] = elements[i];
    }

    Cycle(const Cycle& other) : Cycle(other.elements, other.size) {}

    Cycle(Cycle&& other) noexcept : elements(other.elements), size(other.size) {
        other.elements = nullptr;
        other.size = 0;
    }

    Cycle& operator=(Cycle other) {
        std::swap(elements, other.elements);
        std::swap(size, other.size);
        return *this;
    }

    ~Cycle() { delete[] elements; }

    void apply(int* permutation, size_t size) const {
        (void)size;
        if (this->size < 2) return;
        const int first = permutation[elements[0]];
        for (size_t i = 1; i < this->size; ++i) {
            permutation[elements[i - 1]] = permutation[elements[i]];
        }
        permutation[elements[this->size - 1]] = first;
    }

    friend std::ostream& operator<<(std::ostream& os, const Cycle& c) {
        os << "{";
        for (size_t i = 0; i < c.size; ++i) {
            os << c.elements[i];
            if (i < c.size - 1) os << " ";
        }
        return os << "}";
    }

    Permutation toPermutation(size_t size) const {
        Permutation result(size);
        for (size_t i = 0; i < this->size; ++i) {
            result.mapping[elements[i]] = elements[(i + 1) % this->size];
        }
        return result;
    }
};

#endif
