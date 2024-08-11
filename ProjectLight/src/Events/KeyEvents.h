#pragma once

#include "./Events.h"

class KeyEvent : public Event {
    public:
        int GetKeyCode() const { return m_KeyCode; }

        EVENT_CLASS_CATEGORY(EventCategoryKeyboard | EventCategoryInput)
    protected:
        KeyEvent(const int keycode)
            : m_KeyCode(keycode) {}

        int m_KeyCode;
};

class KeyPressedEvent : public KeyEvent {
    public:
        KeyPressedEvent(const int keycode, bool isRepeat = false)
            : KeyEvent(keycode), m_IsRepeat(isRepeat) {}

        bool IsRepeat() const { return m_IsRepeat; }

        EVENT_CLASS_TYPE(KeyPressed)
    private:
        bool m_IsRepeat;
};

class KeyReleasedEvent : public KeyEvent {
    public:
        KeyReleasedEvent(const int keycode)
            : KeyEvent(keycode) {}

        EVENT_CLASS_TYPE(KeyReleased)
};

class KeyTypedEvent : public KeyEvent {
    public:
        KeyTypedEvent(const int keycode)
            : KeyEvent(keycode) {}

        EVENT_CLASS_TYPE(KeyTyped)
};