/* MPSC (Multi-Producer, Single-Consumer) */

#include <vector>
#include <string>
#include <memory>
#include <thread>
#include <algorithm>
#include <functional>
#include <random>

#include <MessageQueue.hpp>
#include <SystemLogger.hpp>
#include <SensorPressao.hpp>
#include <SensorRadiacao.hpp>
#include <SensorTemperatura.hpp>

struct Message {
    std::string id;
    double value;
};

void ReadSensor(Sensor &sensor, MessageQueue<Message> &msg_queue) {
    std::random_device current_seed; 
    thread_local std::mt19937 engine(current_seed());
    std::uniform_int_distribution<int> distribuition(10, 100);

    for(int i = 0; i < distribuition(engine); i++) {
        Message msg = {
            .id = sensor.GetId(),
            .value = sensor.ReadValue()
        };

        msg_queue.Push(std::move(msg));
    }
}

void Logger(MessageQueue<Message> &msg_queue) {
    auto& logger = SystemLogger::GetInstance();

    constexpr int default_timeout = 1;

    while(1) {
        std::optional<Message> msg = msg_queue.Pop(default_timeout);

        if(msg == std::nullopt) {
            return;
        }

        logger.Log(msg->id, std::to_string(msg->value));
    }
}

int main() {
    MessageQueue<Message> msg_queue;

    SensorTemperatura sensor_temp("sala");
    SensorRadiacao sensor_rad("laboratorio");
    SensorPressao sensor_pre("caldeira");

    std::thread sensor_temp_thread(ReadSensor, std::ref(sensor_temp), std::ref(msg_queue));
    std::thread sensor_rad_thread(ReadSensor, std::ref(sensor_rad), std::ref(msg_queue));
    std::thread sensor_pre_thread(ReadSensor, std::ref(sensor_pre), std::ref(msg_queue));
    std::thread logger_thread(Logger, std::ref(msg_queue));

    sensor_temp_thread.join();
    sensor_rad_thread.join();
    sensor_pre_thread.join();
    logger_thread.join();

    return 0;
}