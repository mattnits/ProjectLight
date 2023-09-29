#pragma once
#include <queue>
class EventObj;

struct EventData {
    int Address;
    int Action;
};

class EventSystem {
public:
    static void CreateQueue();
    static void DeleteQueue();

    static void AddEvent(int Address, int Action);
    static void Poll();
    static void ClearCurrentValue();
    static EventData CurrentValue;
private:
    static std::queue<EventData>* m_EventDataQueue;
};