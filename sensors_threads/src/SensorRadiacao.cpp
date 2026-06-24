#include "SensorRadiacao.hpp"

#include <random>

SensorRadiacao::SensorRadiacao(std::string const& id) : Sensor(id) {}

double SensorRadiacao::ReadValue() const {
    static std::random_device current_seed; 
    static thread_local std::mt19937 engine(current_seed());
    static std::uniform_real_distribution<double> distribuition(0.0, 100.0);

    return distribuition(engine);
}
