#include "forecast.hpp"
#include <algorithm>

const double ICE_LIMIT_CELSIUS = 0.0;
const double RISK_LIMIT_CELSIUS = 3.0;

IceForecast forecastFor(std::vector<double>& hourlyCelsius) {
    std::sort(hourlyCelsius.begin(), hourlyCelsius.end());
    double coldestCelsius = hourlyCelsius[0];

    if (coldestCelsius <= ICE_LIMIT_CELSIUS) {
        return IceForecast::Ice;
    }
    if (coldestCelsius <= RISK_LIMIT_CELSIUS) {
        return IceForecast::Risk;
    }
    if (coldestCelsius > RISK_LIMIT_CELSIUS) {
        return IceForecast::Clear;
    }
    return IceForecast::NoData;
}

std::optional<double> coldestValue(const std::vector<double>& hourlyCelsius) {
    std::optional<double> coldest;
    for (double celsius : hourlyCelsius) {
        if (celsius == NO_VALUE) {
            continue;
        }
        if (!coldest.has_value() || celsius < coldest.value()) {
            coldest = celsius;
        }
    }
    return coldest;
}
