#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

template <typename T>
concept Numeric = is_arithmetic_v<T>;

template <Numeric T>
vector<T> processData(const vector<T>& data, T minThreshold, size_t maxItems) {
    vector<T> result;

    for (T x : data) {
        if (x >= minThreshold) {
            result.push_back(x * x);
        }
    }

    sort(result.rbegin(), result.rend());

    if (result.size() > maxItems) {
        result.resize(maxItems);
    }

    return result;
}

template <Numeric T>
T computeTotal(const vector<T>& values) {
    return accumulate(values.begin(), values.end(), T{});
}

int main() {
    vector<int> data = {2, 5, 3, 8, 4, 6};

    int threshold = 3;
    size_t limit = 3;

    vector<int> squaredTop3 = processData(data, threshold, limit);

    int totalSquared = computeTotal(squaredTop3);

    cout << "Processed values: ";

    for (int x : squaredTop3) {
        cout << x << " ";
    }

    cout << "\nTotal: " << totalSquared << endl;

    return 0;
}
