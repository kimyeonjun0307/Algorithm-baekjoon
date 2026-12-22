#include <iostream>

int countTileSequences(int length)
{
    constexpr int kModulus = 15746;

    int previous = 1; // f(0)
    int current = 1;  // f(1)

    for (int i = 2; i <= length; ++i)
    {
        const int next = (previous + current) % kModulus;
        previous = current;
        current = next;
    }

    return current;
}

int main()
{
    int length = 0;
    std::cin >> length;
    std::cout << countTileSequences(length) << '\n';
}