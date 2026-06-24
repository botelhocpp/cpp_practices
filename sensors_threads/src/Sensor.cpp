#include "Sensor.hpp"

Sensor::Sensor(std::string const& id) : id_(id) {}

std::string const& Sensor::GetId() const {
    return this->id_;
}
