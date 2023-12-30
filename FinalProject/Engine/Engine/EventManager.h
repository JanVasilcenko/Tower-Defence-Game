#pragma once
#include <string>
#include <functional>
#include <map>
#include <vector>
#include <atomic>

class EventManager {
public:
    struct EventData {
        std::vector<std::vector<glm::dvec3>> routes;
        int coinsToDrop;
        int minionDamage;
        int price;
    };

    using Listener = std::function<void(const EventData&)>;
    using ListenerID = int;

    static EventManager& getInstance() {
        static EventManager instance;
        return instance;
    }

    ListenerID startListening(const std::string& eventName, Listener listener) {
        ListenerID id = nextListenerID++;
        listeners[eventName][id] = std::move(listener);
        return id;
    }

    void stopListening(const std::string& eventName, ListenerID id) {
        auto it = listeners.find(eventName);
        if (it != listeners.end()) {
            it->second.erase(id);
        }
    }

    void triggerEvent(const std::string& eventName, const EventData& eventData) {
        auto it = listeners.find(eventName);
        if (it != listeners.end()) {
            auto tempListeners = it->second;

            for (const auto& pair : tempListeners) {
                auto listenerIt = it->second.find(pair.first);
                if (listenerIt != it->second.end()) {
                    listenerIt->second(eventData);
                }
            }
        }
    }

private:
    EventManager() = default;
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;

    std::atomic<ListenerID> nextListenerID{ 0 };
    std::map<std::string, std::map<ListenerID, Listener>> listeners;
};