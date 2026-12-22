#pragma once

#include "Event.h"

class WindowClosedEvent : public Event
{
public:
    WindowClosedEvent() = default;

    EVENT_CLASS_TYPE(WindowClosed)
};