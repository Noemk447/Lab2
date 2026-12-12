#include <iostream>

int countAtLeast(int value, int threshold) {
    int count = 0;
    if (value >= threshold) {
        ++count;
    }
    return count;
}

int main() {
    int res1 = countAtLeast(50, 50);
    int res2 = countAtLeast(49, 50);
    int res3 = countAtLeast(51, 50);

    std::cout << res1 << " " << res2 << " " << res3 << "\n";
    return 0;
}
