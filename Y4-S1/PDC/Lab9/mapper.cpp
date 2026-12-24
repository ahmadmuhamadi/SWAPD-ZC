#include <cctype>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::string w;
    while (std::cin >> w) {
        std::string t;
        for (char c : w)
            if (std::isalnum((unsigned char)c)) t += std::tolower((unsigned char)c);
        if (!t.empty()) std::cout << t << "\t1\n";
    }
}
