#pragma once

#include <string>

class Sensor {
public:
    /* Create the sensor with an id */
    Sensor(std::string const& id);

    /* Default destructor */
    virtual ~Sensor() = default;

    /* Return the sensor id */
    std::string const& GetId() const;

    /* Return the sensor current value (abstract) */
    virtual double ReadValue() const = 0;

private:
    std::string id_;
};