#include <iostream>
#include <fstream>
#include <string>
#include <utility>
#include <cstddef>

struct Order {
    std::string name;
    int quantity;
    double price;
};

constexpr std::size_t N = 5;

double cost(const Order& o) {
    return o.quantity * o.price;
}

bool readOrders(const char* file, Order* a, std::size_t n) {
    std::ifstream in(file);
    if (!in) return false;
    for (std::size_t i = 0; i < n; ++i)
        if (!(in >> a[i].name >> a[i].quantity >> a[i].price) || a[i].quantity < 0 || a[i].price <= 0)
            return false;
    return true;
}

double total(const Order* a, std::size_t n) {
    double sum = 0;
    for (std::size_t i = 0; i < n; ++i) sum += cost(a[i]);
    return sum;
}

void sortOrders(Order* a, std::size_t n) {
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 1; j < n; ++j) {
            if (cost(a[j]) > cost(a[i])) {
                std::swap(a[i], a[j]);
            }
        }
    }
}

bool writeOrders(const char* file, const Order* a, std::size_t n) {
    std::ofstream out(file);
    if (!out) return false;
    for (std::size_t i = 0; i < n; ++i)
        out << a[i].name << ' ' << a[i].quantity << ' ' << a[i].price << ' ' << cost(a[i]) << '\n';
    return true;
}

int main() {
    Order orders[N];
    if (!readOrders("input.txt", orders, N)) {
        std::cout << "Input error\n";
        return 1;
    }
    std::cout << "Total: " << total(orders, N) << '\n';
    sortOrders(orders, N);
    if (!writeOrders("output.txt", orders, N)) {
        std::cout << "Output error\n";
        return 1;
    }
    return 0;
}
