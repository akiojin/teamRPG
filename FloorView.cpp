#include "FloorView.h"

#include <ostream>

void FloorView::ShowCurrentFloor(std::ostream& output, int currentFloor, int lastFloor) const
{
    output << "Floor " << currentFloor << " / " << lastFloor << '\n';
}

void FloorView::ShowClear(std::ostream& output, int lastFloor) const
{
    output << "Floor " << lastFloor << " cleared!\n";
}
