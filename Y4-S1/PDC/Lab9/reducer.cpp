#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::string k, cur;
    long v, sum = 0;
    while (std::cin >> k >> v) {
        if (k != cur) {
            if (!cur.empty()) std::cout << cur << '\t' << sum << '\n';
            cur = k;
            sum = 0;
        }
        sum += v;
    }
    if (!cur.empty()) std::cout << cur << '\t' << sum << '\n';
}
