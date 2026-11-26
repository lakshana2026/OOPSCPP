#include <iostream>
using namespace std;

// Unit definitions
struct Meter {
    static constexpr double factor = 1.0;
};

struct Kilometer {
    static constexpr double factor = 1000.0;
};

struct Centimeter {
    static constexpr double factor = 0.01;
};

struct Millimeter {
    static constexpr double factor = 0.001;
};

// Template class for type-safe quantity
template <typename Unit>
class Quantity {
private:
    double value;

public:
    constexpr Quantity(double v) : value(v) {}

    constexpr double getValue() const {
        return value;
    }

    constexpr Quantity<Unit> operator+(const Quantity<Unit>& other) const {
        return Quantity<Unit>(value + other.value);
    }
};

// Template conversion function
template <typename ToUnit, typename FromUnit>
constexpr Quantity<ToUnit> convert(const Quantity<FromUnit>& quantity) {
    double baseValue = quantity.getValue() * FromUnit::factor;
    double convertedValue = baseValue / ToUnit::factor;
    return Quantity<ToUnit>(convertedValue);
}

int main() {
    constexpr Quantity<Kilometer> routeLeg1(12.5);
    constexpr Quantity<Kilometer> routeLeg2(4.25);
    constexpr auto totalRoute = routeLeg1 + routeLeg2;

    constexpr auto inMeters = convert<Meter>(routeLeg1);
    constexpr auto inCentimeters = convert<Centimeter>(routeLeg1);
    constexpr auto inMillimeters = convert<Millimeter>(routeLeg1);

    cout << "Base Distance (Kilometers): " << routeLeg1.getValue() << " km" << endl;
    cout << "Converted to Meters: " << inMeters.getValue() << " m" << endl;
    cout << "Converted to Centimeters: " << inCentimeters.getValue() << " cm" << endl;
    cout << "Converted to Millimeters: " << inMillimeters.getValue() << " mm" << endl;
    cout << "Combined Route (12.5 km + 4.25 km): " << totalRoute.getValue() << " km" << endl;

    return 0;
}
