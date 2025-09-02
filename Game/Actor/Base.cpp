#include "Base.h"

Base::Base(const Vector2& position)
	: Actor("B", Color::Green, position)
{
	SetSortingOrder(0);
}
