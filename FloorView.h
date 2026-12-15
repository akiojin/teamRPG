#pragma once

#include <iosfwd>

class FloorView
{
public:
    void ShowCurrentFloor(std::ostream& output, int currentFloor, int lastFloor) const;
    void ShowShop(std::ostream& output, int nextFloor) const;
    void ShowClear(std::ostream& output, int lastFloor) const;
};

