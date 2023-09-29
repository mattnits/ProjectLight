#include "Events.h"

std::queue<EventData>* EventSystem::m_EventDataQueue = nullptr;
EventData EventSystem::CurrentValue;

void EventSystem::AddEvent(int Address, int Action) {
    EventData data(Address, Action);
    m_EventDataQueue->push(data);
}

void EventSystem::Poll() {
    if (m_EventDataQueue->size() > 0) {
        CurrentValue = m_EventDataQueue->front();
        m_EventDataQueue->pop();
    }
}

void EventSystem::ClearCurrentValue() {
    CurrentValue = EventData(-1, -1);
}

void EventSystem::CreateQueue() {
    EventSystem::m_EventDataQueue = new std::queue<EventData>();
}

void EventSystem::DeleteQueue() {
    if (EventSystem::m_EventDataQueue) delete EventSystem::m_EventDataQueue;
}