#include <iostream>
#include <type_traits>

struct customSizeOf {
    template <typename T>
    static constexpr std::size_t operator()() {
        // Use pointer arithmetic to calculate the size of the type
        return reinterpret_cast<const char*>(static_cast<const T*>(nullptr) + 1) -
               reinterpret_cast<const char*>(static_cast<const T*>(nullptr));
    }
};

int main() {
    std::cout << "Size of float: " << customSizeOf::<float>() << "\n";
    std::cout << "Size of int: " << customSizeOf::<int>() << "\n";
    std::cout << "Size of double: " << customSizeOf::<double>() << "\n";
    return 0;
}
