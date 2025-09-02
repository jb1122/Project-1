#include "Road.h"

Road::Road(const char* image, const Vector2& position)
	: Actor(image, Color::White, position)
{
	SetSortingOrder(0);
}
