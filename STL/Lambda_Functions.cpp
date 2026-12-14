#include <iostream>
#include <string>
using namespace std;

int main() {
    auto greet = []() {
        cout << "Hello World" << endl;
    };
    greet();

    auto sum = [](int a, int b) {
        return a + b;
    };
    cout << "Sum: " << sum(2, 3) << endl;

    auto operation = [](int x, int y, const string& op) -> double {
        if (op == "sum") return x + y;
        return (x + y) / 2.0;
    };
    cout << "Average: " << operation(1, 2, "avg") << endl;

    int num = 10;

    // Captured by value: the lambda gets a read-only copy
    auto byValue = [num]() {
        cout << "By value: " << num << endl;
    };
    byValue();

    // Captured by reference: changes affect the original variable
    auto byReference = [&num]() {
        num++;
    };
    byReference();
    cout << "After by reference: " << num << endl;

    auto display = [](auto value) {
        cout << value << endl;
    };
    display(1);
    display(2.5);
    display("Kathmandu");

    return 0;
}
