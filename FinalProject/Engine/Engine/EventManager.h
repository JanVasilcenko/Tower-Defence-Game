#pragma once
#include <string>
#include <functional>
#include <map>
#include <vector>

class EventManager {
public:
    struct EventData {
        std::vector<glm::vec2> vectors;
        std::vector<std::vector<glm::dvec3>> routes;
    };

    using Listener = std::function<void(const EventData&)>;

    static EventManager& getInstance() {
        static EventManager instance;
        return instance;
    }

    void startListening(const std::string& eventName, Listener listener) {
        listeners[eventName].push_back(listener);
    }

    void triggerEvent(const std::string& eventName, const EventData& eventData) {
        auto it = listeners.find(eventName);
        if (it != listeners.end()) {
            for (auto& listener : it->second) {
                listener(eventData);
            }
        }
    }

private:
    EventManager() = default;
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;

    std::map<std::string, std::vector<Listener>> listeners;
};
