#include "SensorPressao.hpp"

#include <random>

SensorPressao::SensorPressao(std::string const& id) : Sensor(id) {}

double SensorPressao::ReadValue() const {
    static std::random_device current_seed; 
    static thread_local std::mt19937 engine(current_seed());
    static std::uniform_real_distribution<double> distribuition(10.0, 80.0);

    return distribuition(engine);
}
