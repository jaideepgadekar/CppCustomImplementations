#include <thread>
#include <iostream>

void foo(std::optional<int> val = std::nullopt)
{
    std::cout << val.value_or(30) << "\n";
}

int main() {
    std::optional<int> val = 20;
    foo();
    foo(val);
    return 0;

}
