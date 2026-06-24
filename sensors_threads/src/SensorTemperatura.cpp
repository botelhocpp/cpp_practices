#include "SensorTemperatura.hpp"

#include <random>

/* Thread-safe random generator */
static thread_local std::mt19937 engine(std::random_device{}());

SensorTemperatura::SensorTemperatura(std::string const& id) : Sensor(id) {}

double SensorTemperatura::ReadValue() const {
    static std::uniform_real_distribution<double> distribuition(0.0, 50.0);                                     

    return distribuition(engine);
}

void SensorTemperatura::Calibrate() {
    std::random_device current_seed;
    engine.seed(current_seed());
}
